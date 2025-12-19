#include "Application.h"
#include <stdexcept>

// ============================================================================
// 생성자
// ============================================================================
Application::Application(const Desc &desc)
{
    // TODO: 시스템 초기화 순서
    //
    // 힌트: 초기화 순서가 중요함!
    //   1. Window (그래픽스가 HWND 필요)
    //   2. Graphics (Window의 핸들 사용)
    //   3. Timer 초기화

    // TODO: 윈도우 생성
    // Window::Desc windowDesc;
    // windowDesc.title = desc.title;
    // windowDesc.width = desc.width;
    // windowDesc.height = desc.height;
    // m_window = std::make_unique<Window>(windowDesc);

    // TODO: 리사이즈 콜백 연결
    // 힌트: 람다로 멤버 함수 연결
    // m_window->SetResizeCallback([this](uint32 w, uint32 h) {
    //     HandleResize(w, h);
    // });

    // TODO: 그래픽스 초기화
    // Graphics::Desc graphicsDesc;
    // graphicsDesc.hwnd = m_window->GetHandle();
    // graphicsDesc.width = desc.width;
    // graphicsDesc.height = desc.height;
    // graphicsDesc.vsync = desc.vsync;
    // #ifdef _DEBUG
    // graphicsDesc.debug = true;
    // #else
    // graphicsDesc.debug = false;
    // #endif
    // m_graphics = std::make_unique<Graphics>(graphicsDesc);

    // TODO: 타이머 리셋
    // m_timer.Reset();
}

// ============================================================================
// 소멸자
// ============================================================================
Application::~Application()
{
    // unique_ptr가 역순으로 자동 해제
    // Graphics가 Window보다 먼저 해제됨
}

// ============================================================================
// 메인 루프
// ============================================================================
int Application::Run()
{
    // TODO: 게임 루프 구현
    //
    // 힌트: 기본 게임 루프 구조
    //
    // OnInitialize();        // 초기화 콜백
    //
    // while (m_running) {
    //     // 1. 메시지 처리
    //     if (!m_window->ProcessMessages()) {
    //         break;
    //     }
    //
    //     // 2. 최소화 상태면 대기
    //     if (m_window->IsMinimized()) {
    //         Sleep(100);
    //         continue;
    //     }
    //
    //     // 3. 프레임 처리
    //     ProcessFrame();
    // }
    //
    // OnShutdown();          // 종료 콜백

    return 0;
}

// ============================================================================
// 프레임 처리
// ============================================================================
void Application::ProcessFrame()
{
    // TODO: 단일 프레임 처리
    //
    // 힌트:
    // 1. 타이머 업데이트
    // m_timer.Tick();
    // float deltaTime = m_timer.GetDeltaTime();
    //
    // 2. 업데이트 (게임 로직)
    // OnUpdate(deltaTime);
    //
    // 3. 렌더링
    // m_graphics->BeginFrame(m_clearColor.data());
    // OnRender();
    // m_graphics->EndFrame();
}

// ============================================================================
// 리사이즈 처리
// ============================================================================
void Application::HandleResize(uint32 width, uint32 height)
{
    // TODO: 크기 변경 처리
    //
    // 힌트:
    // if (m_graphics) {
    //     m_graphics->Resize(width, height);
    // }
    // OnResize(width, height);
}
