#pragma once

#include "Core/Common.h"
#include <atomic>
#include <functional>

// ============================================================================
// Window 클래스
// Win32 윈도우를 RAII 패턴으로 관리합니다.
// ============================================================================
//
// 📖 학습 포인트:
//   - Win32 윈도우 생성 및 관리
//   - 메시지 루프와 WindowProc
//   - RAII 패턴 적용 (생성자에서 생성, 소멸자에서 파괴)
//   - static 콜백과 인스턴스 연결 (GWLP_USERDATA)
//
// ============================================================================

class Window
{
  public:
    // 윈도우 생성 설정
    struct Desc
    {
        std::wstring title = L"DX11 Engine";
        uint32 width = 1280;
        uint32 height = 720;
    };

    // 크기 변경 콜백 타입
    using ResizeCallback = std::function<void(uint32, uint32)>;

    // 생성자: 윈도우 생성
    explicit Window(const Desc &desc);

    // 소멸자: 윈도우 파괴
    ~Window();

    // 복사 금지
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;

    // 이동 허용 (선택적 구현)
    Window(Window &&other) noexcept;
    Window &operator=(Window &&other) noexcept;

    // 메시지 처리 (false 반환 시 종료)
    bool ProcessMessages();

    // 접근자
    HWND GetHandle() const
    {
        return m_hwnd;
    }
    uint32 GetWidth() const
    {
        return m_width;
    }
    uint32 GetHeight() const
    {
        return m_height;
    }
    float GetAspectRatio() const;
    bool IsMinimized() const
    {
        return m_minimized;
    }

    // 콜백 설정
    void SetResizeCallback(ResizeCallback callback);

  private:
    // ========================================================================
    // 정적 윈도우 프로시저
    // ========================================================================
    // 힌트: Windows가 호출하는 콜백 함수
    // 힌트: GWLP_USERDATA를 통해 Window* 인스턴스를 얻어야 함
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    // 인스턴스별 메시지 처리
    LRESULT HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    // 윈도우 클래스 등록/해제
    static void RegisterWindowClass();
    static void UnregisterWindowClass();

    // ========================================================================
    // 멤버 변수
    // ========================================================================
    HWND m_hwnd = nullptr;
    uint32 m_width = 0;
    uint32 m_height = 0;
    bool m_minimized = false;
    ResizeCallback m_resizeCallback;

    // 클래스 등록 관리 (참조 카운팅)
    static std::atomic<int> s_windowCount;
    static constexpr const wchar_t *CLASS_NAME = L"DX11EngineWindowClass";
};
