#include "Window.h"
#include <stdexcept>

// 정적 멤버 초기화
std::atomic<int> Window::s_windowCount = 0;

// ============================================================================
// 생성자
// ============================================================================
Window::Window(const Desc &desc) : m_width(desc.width), m_height(desc.height) {

    // TODO: 윈도우 클래스 등록
    // 힌트: s_windowCount가 0일 때만 RegisterWindowClass() 호출
    // 힌트: 원자적 연산으로 카운트 증가 (fetch_add)

    // TODO: 클라이언트 영역 크기 계산
    // 힌트: AdjustWindowRectEx() 사용
    // 힌트: 윈도우 스타일: WS_OVERLAPPEDWINDOW
    // 힌트: 확장 스타일: WS_EX_OVERLAPPEDWINDOW
    //
    // RECT windowRect = { 0, 0, static_cast<LONG>(m_width),
    // static_cast<LONG>(m_height) }; AdjustWindowRectEx(&windowRect, ???, FALSE,
    // ???);

    // TODO: 윈도우 생성
    // 힌트: CreateWindowExW() 사용
    // 힌트: 생성 직후 this 포인터를 GWLP_USERDATA에 저장
    // 힌트: SetWindowLongPtr(m_hwnd, GWLP_USERDATA,
    // reinterpret_cast<LONG_PTR>(this));
    //
    // m_hwnd = CreateWindowExW(
    //     WS_EX_OVERLAPPEDWINDOW,    // 확장 스타일
    //     CLASS_NAME,                 // 윈도우 클래스 이름
    //     desc.title.c_str(),         // 윈도우 제목
    //     WS_OVERLAPPEDWINDOW,        // 스타일
    //     ???, ???,                   // 위치 (CW_USEDEFAULT 사용 권장)
    //     ???, ???,                   // 크기 (windowRect에서 계산)
    //     nullptr,                    // 부모 윈도우
    //     nullptr,                    // 메뉴
    //     GetModuleHandle(nullptr),   // 인스턴스 핸들
    //     nullptr                     // 추가 데이터
    // );

    // TODO: 생성 실패 처리
    // 힌트: m_hwnd가 nullptr이면 throw std::runtime_error

    // TODO: 윈도우 표시
    // 힌트: ShowWindow(m_hwnd, SW_SHOW);
    // 힌트: UpdateWindow(m_hwnd);
}

// ============================================================================
// 소멸자
// ============================================================================
Window::~Window() {
    // TODO: 윈도우 파괴
    // 힌트: m_hwnd가 유효하면 DestroyWindow() 호출

    // TODO: 윈도우 클래스 해제
    // 힌트: s_windowCount 감소 후 0이면 UnregisterWindowClass() 호출
    // 힌트: fetch_sub()로 원자적 감소
}

// ============================================================================
// 이동 생성자
// ============================================================================
Window::Window(Window &&other) noexcept
    : m_hwnd(other.m_hwnd),
      m_width(other.m_width),
      m_height(other.m_height),
      m_minimized(other.m_minimized),
      m_resizeCallback(std::move(other.m_resizeCallback)) {
    // TODO: 이동 처리
    // 힌트: other.m_hwnd를 nullptr로 설정 (소멸자에서 이중 파괴 방지)
    // 힌트: GWLP_USERDATA를 새 인스턴스로 업데이트
}

// ============================================================================
// 이동 대입 연산자
// ============================================================================
Window &Window::operator=(Window &&other) noexcept {
    if (this != &other) {
        // TODO: 기존 리소스 해제 후 이동
        // 힌트: 현재 윈도우 파괴 → other의 멤버 복사 → other 무효화
    }
    return *this;
}

// ============================================================================
// 메시지 처리
// ============================================================================
bool Window::ProcessMessages() {
    MSG msg = {};

    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_QUIT) {
            return false;
        }
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return true;
}

// ============================================================================
// 종횡비 계산
// ============================================================================
float Window::GetAspectRatio() const {
    // TODO: 종횡비 계산
    // 힌트: width / height (0으로 나누기 주의)
    return 1.0f;
}

// ============================================================================
// 콜백 설정
// ============================================================================
void Window::SetResizeCallback(ResizeCallback callback) {
    m_resizeCallback = std::move(callback);
}

// ============================================================================
// 정적 윈도우 프로시저
// ============================================================================
LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    // TODO: 인스턴스 포인터 획득
    // 힌트: GetWindowLongPtr(hwnd, GWLP_USERDATA)로 Window* 획득
    // 힌트: 포인터가 유효하면 HandleMessage() 호출
    // 힌트: 그렇지 않으면 DefWindowProc() 호출
    //
    // Window* window = reinterpret_cast<Window*>(GetWindowLongPtr(hwnd,
    // GWLP_USERDATA)); if (window) {
    //     return window->HandleMessage(msg, wParam, lParam);
    // }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ============================================================================
// 인스턴스별 메시지 처리
// ============================================================================
LRESULT Window::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        // TODO: WM_DESTROY 처리
        // 힌트: PostQuitMessage(0)으로 WM_QUIT 메시지 전송
        // case WM_DESTROY:
        //     PostQuitMessage(0);
        //     return 0;

        // TODO: WM_SIZE 처리
        // 힌트: LOWORD(lParam)이 새 너비, HIWORD(lParam)이 새 높이
        // 힌트: wParam == SIZE_MINIMIZED이면 m_minimized = true
        // 힌트: 크기가 변경되면 m_resizeCallback 호출
        // case WM_SIZE:
        //     m_width = LOWORD(lParam);
        //     m_height = HIWORD(lParam);
        //     m_minimized = (wParam == SIZE_MINIMIZED);
        //     if (m_resizeCallback && !m_minimized) {
        //         m_resizeCallback(m_width, m_height);
        //     }
        //     return 0;

        // TODO: WM_KEYDOWN 처리 (옵션)
        // 힌트: ESC 키로 윈도우 닫기
        // case WM_KEYDOWN:
        //     if (wParam == VK_ESCAPE) {
        //         PostMessage(m_hwnd, WM_CLOSE, 0, 0);
        //     }
        //     return 0;

    default:
        break;
    }

    return DefWindowProc(m_hwnd, msg, wParam, lParam);
}

// ============================================================================
// 윈도우 클래스 등록
// ============================================================================
void Window::RegisterWindowClass() {
    WNDCLASSEXW wc = {.cbSize = sizeof(WNDCLASSEXW),
                      .style = CS_HREDRAW | CS_VREDRAW,                                  // 크기 변경 시 다시 그리기
                      .lpfnWndProc = WindowProc,                                         // 윈도우 프로시저
                      .cbClsExtra = 0,                                                   // 클래스 여분 데이터
                      .cbWndExtra = 0,                                                   // 윈도우 여분 데이터
                      .hInstance = GetModuleHandle(nullptr),                             // 인스턴스 핸들
                      .hIcon = LoadIcon(nullptr, IDI_APPLICATION),                       // 기본 아이콘
                      .hCursor = LoadCursor(nullptr, IDC_ARROW),                         // 기본 커서
                      .hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)), // 배경 브러시
                      .lpszMenuName = nullptr,                                           // 메뉴 이름
                      .lpszClassName = CLASS_NAME,                                       // 클래스 이름
                      .hIconSm = LoadIcon(nullptr, IDI_APPLICATION)};                    // 작은 아이콘

    if (!RegisterClassExW(&wc)) {
        throw std::runtime_error("Failed to register window class");
    }
}

// ============================================================================
// 윈도우 클래스 해제
// ============================================================================
void Window::UnregisterWindowClass() {
    UnregisterClassW(CLASS_NAME, GetModuleHandle(nullptr));
}
