# Win32 윈도우 생성 심화

## 📋 개요

게임 엔진의 기반이 되는 Window 클래스를 설계하고 구현합니다.
RAII 패턴을 적용하여 안전하게 윈도우를 관리합니다.

---

## 1. Window 클래스 설계

### 1.1 책임 분리

```
Window 클래스의 책임:
├── 윈도우 생성 및 파괴
├── 메시지 처리 (입력 전달)
├── 크기/상태 정보 제공
└── 윈도우 핸들 제공 (렌더러용)

Window 클래스가 하지 않을 것:
├── 렌더링 (Renderer의 책임)
├── 게임 로직 (Application의 책임)
└── 입력 상태 관리 (Input System의 책임)
```

### 1.2 인터페이스 설계

```cpp
class Window {
public:
    struct Desc {
        std::wstring title = L"DX11 Engine";
        uint32_t width = 1280;
        uint32_t height = 720;
        bool resizable = true;
    };

    explicit Window(const Desc& desc);
    ~Window();
    
    // 복사 금지, 이동 가능
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) noexcept;
    Window& operator=(Window&&) noexcept;
    
    // 메시지 처리
    bool ProcessMessages();  // false면 종료 요청
    
    // 정보 조회
    HWND GetHandle() const;
    uint32_t GetWidth() const;
    uint32_t GetHeight() const;
    float GetAspectRatio() const;
    bool IsMinimized() const;
    
    // 이벤트 콜백 (선택적)
    using ResizeCallback = std::function<void(uint32_t, uint32_t)>;
    void SetResizeCallback(ResizeCallback callback);

private:
    static LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);
    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    
    HWND m_hwnd = nullptr;
    uint32_t m_width = 0;
    uint32_t m_height = 0;
    bool m_minimized = false;
    ResizeCallback m_resizeCallback;
    
    // 클래스 등록 관리
    static std::atomic<int> s_windowCount;
    static constexpr const wchar_t* CLASS_NAME = L"DX11EngineWindowClass";
};
```

---

## 2. 싱글톤 윈도우 클래스 vs 인스턴스별 클래스

### 2.1 두 가지 접근법

**접근법 1: 전역 윈도우 클래스 (한 번만 등록)**
- 장점: 단순함
- 단점: 여러 윈도우 타입 지원 어려움

**접근법 2: 인스턴스별 윈도우 클래스**
- 장점: 각 윈도우가 다른 설정 가능
- 단점: 복잡함

우리는 **접근법 1**을 사용하되, 참조 카운팅으로 정리:

```cpp
// 첫 번째 Window 생성 시 RegisterClass
// 마지막 Window 파괴 시 UnregisterClass
```

---

## 3. this 포인터를 WindowProc에 전달하기

### 3.1 문제

`WindowProc`은 static 함수라서 `this`를 직접 사용할 수 없습니다.

### 3.2 해결: GWLP_USERDATA 사용

```cpp
// 생성 시 this 포인터 저장
HWND hwnd = CreateWindowEx(
    ...,
    this  // lpParam으로 this 전달
);

// WM_CREATE에서 저장
case WM_CREATE: {
    CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
    Window* window = static_cast<Window*>(cs->lpCreateParams);
    SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(window));
    return 0;
}

// 이후 메시지에서 꺼내기
Window* window = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
if (window) {
    return window->HandleMessage(uMsg, wParam, lParam);
}
```

---

## 4. 정확한 클라이언트 크기 설정

### 4.1 문제

`CreateWindowEx`의 width/height는 **전체 윈도우 크기**입니다.
테두리와 타이틀바를 포함합니다.

### 4.2 해결: AdjustWindowRect

```cpp
RECT rc = { 0, 0, static_cast<LONG>(width), static_cast<LONG>(height) };
AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

int windowWidth = rc.right - rc.left;
int windowHeight = rc.bottom - rc.top;

HWND hwnd = CreateWindowEx(
    0,
    CLASS_NAME,
    title.c_str(),
    WS_OVERLAPPEDWINDOW,
    CW_USEDEFAULT, CW_USEDEFAULT,
    windowWidth, windowHeight,  // 조정된 크기 사용
    nullptr, nullptr,
    GetModuleHandle(nullptr),
    this
);
```

---

## 5. 메시지 처리 전략

### 5.1 게임 루프와 메시지 처리

```cpp
bool Window::ProcessMessages() {
    MSG msg = {};
    
    // PM_REMOVE: 큐에서 메시지 제거
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            return false;  // 종료 요청
        }
        
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return true;  // 계속 실행
}
```

### 5.2 중요 메시지 처리

```cpp
LRESULT Window::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
        
    case WM_SIZE: {
        m_width = LOWORD(lParam);
        m_height = HIWORD(lParam);
        m_minimized = (wParam == SIZE_MINIMIZED);
        
        if (m_resizeCallback && !m_minimized) {
            m_resizeCallback(m_width, m_height);
        }
        return 0;
    }
    
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            PostMessage(m_hwnd, WM_CLOSE, 0, 0);
        }
        return 0;
        
    case WM_GETMINMAXINFO: {
        // 최소 크기 제한
        MINMAXINFO* mmi = reinterpret_cast<MINMAXINFO*>(lParam);
        mmi->ptMinTrackSize.x = 320;
        mmi->ptMinTrackSize.y = 240;
        return 0;
    }
    }
    
    return DefWindowProc(m_hwnd, msg, wParam, lParam);
}
```

---

## 6. 리소스 정리 (RAII)

### 6.1 소멸자에서 정리

```cpp
Window::~Window() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
    }
    
    // 마지막 윈도우면 클래스 해제
    if (--s_windowCount == 0) {
        UnregisterClass(CLASS_NAME, GetModuleHandle(nullptr));
    }
}
```

### 6.2 이동 연산

```cpp
Window::Window(Window&& other) noexcept
    : m_hwnd(other.m_hwnd)
    , m_width(other.m_width)
    , m_height(other.m_height)
    , m_minimized(other.m_minimized)
    , m_resizeCallback(std::move(other.m_resizeCallback))
{
    other.m_hwnd = nullptr;
    
    // GWLP_USERDATA 업데이트
    if (m_hwnd) {
        SetWindowLongPtr(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    }
}
```

---

## 7. 고DPI 지원 (선택적이지만 권장)

### 7.1 DPI Awareness 설정

```cpp
// main() 시작 부분에서
SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
```

또는 manifest 파일에서 설정.

### 7.2 DPI 스케일링 고려

```cpp
float GetDpiScale(HWND hwnd) {
    UINT dpi = GetDpiForWindow(hwnd);
    return dpi / 96.0f;  // 96 DPI가 기준 (100%)
}
```

---

## 8. 에러 처리

### 8.1 Windows 에러 메시지

```cpp
std::string GetLastErrorString() {
    DWORD error = GetLastError();
    if (error == 0) return "";
    
    LPSTR buffer = nullptr;
    DWORD size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
        nullptr, error, 0,
        reinterpret_cast<LPSTR>(&buffer), 0, nullptr
    );
    
    std::string message(buffer, size);
    LocalFree(buffer);
    return message;
}
```

### 8.2 생성 실패 시 예외

```cpp
Window::Window(const Desc& desc) {
    // ... 생성 코드 ...
    
    if (!m_hwnd) {
        throw std::runtime_error("윈도우 생성 실패: " + GetLastErrorString());
    }
}
```

---

## ✅ 구현 체크리스트

- [ ] WNDCLASSEX 등록 (참조 카운팅)
- [ ] CreateWindowEx로 윈도우 생성
- [ ] AdjustWindowRect로 정확한 클라이언트 크기
- [ ] GWLP_USERDATA로 this 포인터 전달
- [ ] WM_DESTROY에서 PostQuitMessage
- [ ] WM_SIZE에서 크기 추적 및 콜백
- [ ] ProcessMessages 구현 (PeekMessage)
- [ ] RAII: 소멸자에서 DestroyWindow
- [ ] 이동 생성자/대입 연산자 구현

---

## 🔗 다음 문서

[게임 루프 패턴](02-game-loop-patterns.md)으로 이동하세요.
