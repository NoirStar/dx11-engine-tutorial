#pragma once

#include "Core/Common.h"
#include "Core/Timer.h"
#include "Graphics/Graphics.h"
#include "Platform/Window.h"
#include <memory>

// ============================================================================
// Application 클래스
// 엔진의 메인 진입점 및 게임 루프를 관리합니다.
// ============================================================================
//
// 📖 학습 포인트:
//   - 게임 루프 구조 (입력 → 업데이트 → 렌더링)
//   - 시스템 초기화 순서와 종료 순서
//   - Delta Time 기반 업데이트
//   - Fixed Timestep 옵션
//
// ============================================================================

class Application
{
  public:
    // 애플리케이션 설정
    struct Desc
    {
        std::wstring title = L"DX11 Engine";
        uint32 width = 1280;
        uint32 height = 720;
        bool vsync = true;
    };

    // 생성/소멸
    explicit Application(const Desc &desc);
    virtual ~Application();

    // 복사/이동 금지 (싱글톤 유사 패턴)
    Application(const Application &) = delete;
    Application &operator=(const Application &) = delete;

    // ========================================================================
    // 메인 루프
    // ========================================================================
    int Run();

    // ========================================================================
    // 이벤트 핸들러 (서브클래스에서 오버라이드)
    // ========================================================================
  protected:
    virtual void OnInitialize()
    {
    }
    virtual void OnUpdate(float deltaTime)
    {
        (void)deltaTime;
    }
    virtual void OnRender()
    {
    }
    virtual void OnShutdown()
    {
    }
    virtual void OnResize(uint32 width, uint32 height)
    {
        (void)width;
        (void)height;
    }

    // ========================================================================
    // 서브시스템 접근
    // ========================================================================
    Window &GetWindow()
    {
        return *m_window;
    }
    Graphics &GetGraphics()
    {
        return *m_graphics;
    }
    Timer &GetTimer()
    {
        return m_timer;
    }

    // 실행 종료 요청
    void Quit()
    {
        m_running = false;
    }

  private:
    // 프레임 처리
    void ProcessFrame();

    // 리사이즈 콜백
    void HandleResize(uint32 width, uint32 height);

    // ========================================================================
    // 서브시스템
    // ========================================================================
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Graphics> m_graphics;
    Timer m_timer;

    // 상태
    bool m_running = true;

    // 렌더링 설정
    std::array<float, 4> m_clearColor = {0.1f, 0.1f, 0.2f, 1.0f};
};
