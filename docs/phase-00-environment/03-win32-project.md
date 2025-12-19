# Win32 프로젝트 이해

## 📋 개요

Win32는 Windows 운영체제의 네이티브 API입니다.
게임 엔진에서는 윈도우 생성, 입력 처리, 메시지 루프 등에 Win32를 사용합니다.

---

## 1. Win32 vs 다른 방식

### 1.1 윈도우 생성 방법 비교

| 방식 | 장점 | 단점 | 게임 엔진 적합도 |
|------|------|------|------------------|
| **Win32 API** | 완전한 제어, 최적 성능 | 복잡한 코드 | ⭐⭐⭐⭐⭐ |
| MFC | 빠른 개발 | 오버헤드, 복잡한 상속 | ⭐⭐ |
| WinForms | 쉬운 UI | .NET 필요, 성능 | ⭐ |
| GLFW/SDL | 크로스 플랫폼 | 추상화 레이어 | ⭐⭐⭐ |

### 1.2 왜 Win32를 직접 사용하는가?

1. **최대 제어권**: 모든 동작을 직접 제어
2. **최소 오버헤드**: 추가 레이어 없음
3. **업계 표준**: 대부분의 상용 엔진이 Win32 사용
4. **면접 필수 지식**: 엔진 개발자 면접 단골 주제

---

## 2. Win32 핵심 개념

### 2.1 Windows 프로그램 구조

```
┌─────────────────────────────────────────┐
│            WinMain()                     │
│  ┌─────────────────────────────────────┐│
│  │ 1. 윈도우 클래스 등록               ││
│  │    RegisterClassEx()                ││
│  └─────────────────────────────────────┘│
│  ┌─────────────────────────────────────┐│
│  │ 2. 윈도우 생성                      ││
│  │    CreateWindowEx()                 ││
│  └─────────────────────────────────────┘│
│  ┌─────────────────────────────────────┐│
│  │ 3. 메시지 루프                      ││
│  │    while (GetMessage/PeekMessage)   ││
│  │    {                                ││
│  │        TranslateMessage()           ││
│  │        DispatchMessage()            ││
│  │    }                                ││
│  └─────────────────────────────────────┘│
└─────────────────────────────────────────┘
         │
         ▼
┌─────────────────────────────────────────┐
│         WindowProc()                     │
│  - WM_CREATE  : 윈도우 생성 시          │
│  - WM_SIZE    : 크기 변경 시            │
│  - WM_KEYDOWN : 키 입력 시              │
│  - WM_DESTROY : 윈도우 파괴 시          │
│  - WM_PAINT   : 그리기 요청 시          │
└─────────────────────────────────────────┘
```

### 2.2 핵심 타입들

```cpp
// Windows 기본 타입
HWND     // Window Handle - 윈도우 식별자
HINSTANCE// Instance Handle - 프로그램 인스턴스
MSG      // Message 구조체
WPARAM   // Word Parameter (포인터 크기 정수)
LPARAM   // Long Parameter (포인터 크기 정수)
LRESULT  // Long Result (콜백 반환값)

// 문자열 타입
LPCWSTR  // Long Pointer to Const Wide String (const wchar_t*)
LPCTSTR  // Long Pointer to Const TCHAR String (유니코드 호환)
```

### 2.3 유니코드 설정

현대 Windows 개발은 유니코드(UTF-16)를 사용합니다.

```cpp
// 프로젝트 설정: 문자 집합 → 유니코드 사용

// 또는 코드에서 정의
#define UNICODE
#define _UNICODE

// 문자열 리터럴
L"Hello"     // 와이드 문자열 (wchar_t*)
TEXT("Hello") // 매크로 (유니코드면 L"Hello", 아니면 "Hello")
```

---

## 3. WinMain 함수

### 3.1 콘솔 vs Windows 프로그램

```cpp
// 콘솔 프로그램 (우리가 아는 것)
int main(int argc, char* argv[])

// Windows 프로그램
int WINAPI WinMain(
    HINSTANCE hInstance,      // 현재 인스턴스 핸들
    HINSTANCE hPrevInstance,  // 항상 NULL (16비트 호환용)
    LPSTR lpCmdLine,          // 명령줄 인자
    int nCmdShow              // 윈도우 표시 방법
)
```

### 3.2 현대적 진입점

```cpp
// 유니코드 버전 (권장)
int WINAPI wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow
)
```

### 3.3 SAL 어노테이션

```cpp
_In_      // 입력 매개변수
_Out_     // 출력 매개변수
_Inout_   // 입출력 매개변수
_In_opt_  // 선택적 입력 (NULL 가능)
```

---

## 4. 윈도우 클래스 등록

### 4.1 WNDCLASSEX 구조체

```cpp
WNDCLASSEX wc = {};
wc.cbSize        = sizeof(WNDCLASSEX);      // 구조체 크기
wc.style         = CS_HREDRAW | CS_VREDRAW; // 클래스 스타일
wc.lpfnWndProc   = WindowProc;              // 윈도우 프로시저
wc.cbClsExtra    = 0;                       // 클래스 추가 메모리
wc.cbWndExtra    = 0;                       // 윈도우 추가 메모리
wc.hInstance     = hInstance;               // 인스턴스 핸들
wc.hIcon         = LoadIcon(nullptr, IDI_APPLICATION);
wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
wc.lpszMenuName  = nullptr;                 // 메뉴 없음
wc.lpszClassName = L"DX11EngineClass";      // 클래스 이름
wc.hIconSm       = LoadIcon(nullptr, IDI_APPLICATION);

RegisterClassEx(&wc);
```

### 4.2 주요 클래스 스타일

| 스타일 | 설명 |
|--------|------|
| CS_HREDRAW | 너비 변경 시 전체 다시 그리기 |
| CS_VREDRAW | 높이 변경 시 전체 다시 그리기 |
| CS_OWNDC | 윈도우별 고유 DC (OpenGL용) |
| CS_DBLCLKS | 더블클릭 메시지 활성화 |

---

## 5. 윈도우 생성

### 5.1 CreateWindowEx 함수

```cpp
HWND hwnd = CreateWindowEx(
    0,                          // 확장 스타일
    L"DX11EngineClass",        // 클래스 이름
    L"DX11 Engine",            // 윈도우 제목
    WS_OVERLAPPEDWINDOW,       // 윈도우 스타일
    CW_USEDEFAULT,             // X 위치
    CW_USEDEFAULT,             // Y 위치
    1280,                      // 너비
    720,                       // 높이
    nullptr,                   // 부모 윈도우
    nullptr,                   // 메뉴
    hInstance,                 // 인스턴스
    nullptr                    // 추가 데이터
);
```

### 5.2 주요 윈도우 스타일

| 스타일 | 설명 |
|--------|------|
| WS_OVERLAPPEDWINDOW | 표준 윈도우 (제목, 테두리, 버튼) |
| WS_POPUP | 테두리 없는 윈도우 |
| WS_VISIBLE | 생성 시 바로 표시 |
| WS_MAXIMIZE | 최대화 상태로 시작 |

### 5.3 클라이언트 영역 vs 윈도우 영역

```
┌─────────────────────────────────────┐ ─┐
│ ▢ DX11 Engine         ─ □ ✕        │  │ 타이틀 바
├─────────────────────────────────────┤ ─┤
│                                     │  │
│      클라이언트 영역                │  │ 실제 렌더링 영역
│      (실제 렌더링 영역)              │  │
│                                     │  │
└─────────────────────────────────────┘ ─┘
```

정확한 클라이언트 크기를 원한다면:

```cpp
RECT rc = { 0, 0, 1280, 720 };
AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
// rc.right - rc.left, rc.bottom - rc.top 를 CreateWindowEx에 사용
```

---

## 6. 메시지 루프

### 6.1 GetMessage vs PeekMessage

```cpp
// GetMessage - 메시지가 올 때까지 대기 (일반 앱용)
while (GetMessage(&msg, nullptr, 0, 0))
{
    TranslateMessage(&msg);
    DispatchMessage(&msg);
}

// PeekMessage - 메시지가 없으면 바로 반환 (게임용!)
while (true)
{
    if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
            break;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    else
    {
        // 메시지가 없을 때 게임 로직 실행!
        Update();
        Render();
    }
}
```

### 6.2 게임 루프의 구조

```cpp
while (isRunning)
{
    // 1. 메시지 처리
    ProcessMessages();
    
    // 2. 입력 처리
    ProcessInput();
    
    // 3. 게임 로직 업데이트
    Update(deltaTime);
    
    // 4. 렌더링
    Render();
    
    // 5. 프레임 동기화
    // (VSync 또는 수동 제어)
}
```

---

## 7. 윈도우 프로시저

### 7.1 기본 구조

```cpp
LRESULT CALLBACK WindowProc(
    HWND hwnd,      // 메시지를 받은 윈도우
    UINT uMsg,      // 메시지 종류
    WPARAM wParam,  // 메시지 파라미터 1
    LPARAM lParam   // 메시지 파라미터 2
)
{
    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
        
    case WM_SIZE:
        // 윈도우 크기 변경 처리
        return 0;
        
    case WM_KEYDOWN:
        // 키 입력 처리
        return 0;
    }
    
    // 처리하지 않은 메시지는 기본 처리
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
```

### 7.2 자주 사용하는 메시지

| 메시지 | 시점 | 용도 |
|--------|------|------|
| WM_CREATE | 윈도우 생성 직후 | 초기화 |
| WM_DESTROY | 윈도우 파괴 시 | 정리, PostQuitMessage |
| WM_SIZE | 크기 변경 | 백버퍼 리사이즈 |
| WM_KEYDOWN | 키 누름 | 입력 처리 |
| WM_KEYUP | 키 뗌 | 입력 처리 |
| WM_MOUSEMOVE | 마우스 이동 | 카메라 등 |
| WM_LBUTTONDOWN | 좌클릭 | 입력 처리 |
| WM_CLOSE | 닫기 버튼 | 종료 확인 |

### 7.3 키보드 입력 상세

```cpp
case WM_KEYDOWN:
    // wParam = 가상 키 코드
    if (wParam == VK_ESCAPE)
    {
        PostQuitMessage(0);
    }
    
    // 반복 입력 감지
    bool wasPressed = (lParam & (1 << 30)) != 0;
    return 0;
```

---

## 8. 전체 예제 구조

```cpp
#define WIN32_LEAN_AND_MEAN  // 불필요한 헤더 제외
#include <Windows.h>

// 전방 선언
LRESULT CALLBACK WindowProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow)
{
    // 1. 윈도우 클래스 등록
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"DX11EngineClass";
    RegisterClassEx(&wc);
    
    // 2. 윈도우 생성
    HWND hwnd = CreateWindowEx(
        0,
        L"DX11EngineClass",
        L"DX11 Engine",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1280, 720,
        nullptr, nullptr,
        hInstance, nullptr
    );
    
    ShowWindow(hwnd, nCmdShow);
    
    // 3. 메시지 루프
    MSG msg = {};
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            // 게임 루프
        }
    }
    
    return static_cast<int>(msg.wParam);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
```

---

## ✅ 체크리스트

- [ ] Win32 프로그램 구조 이해 (WinMain, 클래스, 윈도우, 메시지)
- [ ] WNDCLASSEX 구조체 각 필드 이해
- [ ] CreateWindowEx 파라미터 이해
- [ ] GetMessage vs PeekMessage 차이 이해
- [ ] WindowProc 콜백 함수 이해
- [ ] 주요 메시지 (WM_*) 종류 숙지

---

## 🔗 다음 문서

[DXGI 개념](04-dxgi-concept.md)으로 이동하세요.
