#pragma once

#include "Core/Common.h"
#include <array>

// ============================================================================
// Graphics 클래스
// DirectX 11 디바이스 및 렌더링 컨텍스트를 관리합니다.
// ============================================================================
//
// 📖 학습 포인트:
//   - D3D11 Device, DeviceContext 생성
//   - DXGI SwapChain 생성 및 Present
//   - RenderTargetView, DepthStencilView 생성
//   - 화면 크기 변경 처리 (Resize)
//   - ComPtr을 통한 리소스 관리
//
// ============================================================================

// 전방 선언
class Window;

class Graphics
{
  public:
    // 초기화 설정
    struct Desc
    {
        HWND hwnd = nullptr;
        uint32 width = 1280;
        uint32 height = 720;
        bool vsync = true;
        bool debug = true; // D3D11 디버그 레이어 활성화
    };

    // 생성/소멸
    explicit Graphics(const Desc &desc);
    ~Graphics();

    // 복사 금지
    Graphics(const Graphics &) = delete;
    Graphics &operator=(const Graphics &) = delete;

    // ========================================================================
    // 렌더링 프레임
    // ========================================================================
    void BeginFrame(const float clearColor[4]);
    void EndFrame();

    // ========================================================================
    // 리사이즈 처리
    // ========================================================================
    void Resize(uint32 width, uint32 height);

    // ========================================================================
    // 접근자
    // ========================================================================
    ID3D11Device *GetDevice() const
    {
        return m_device.Get();
    }
    ID3D11DeviceContext *GetContext() const
    {
        return m_context.Get();
    }
    IDXGISwapChain *GetSwapChain() const
    {
        return m_swapChain.Get();
    }

    uint32 GetWidth() const
    {
        return m_width;
    }
    uint32 GetHeight() const
    {
        return m_height;
    }

    // ========================================================================
    // 유틸리티
    // ========================================================================
    void SetViewport(uint32 width, uint32 height);
    D3D_FEATURE_LEVEL GetFeatureLevel() const
    {
        return m_featureLevel;
    }

  private:
    // 초기화 헬퍼 함수들
    void CreateDeviceAndContext(bool debug);
    void CreateSwapChain(HWND hwnd, uint32 width, uint32 height);
    void CreateRenderTargetView();
    void CreateDepthStencilView(uint32 width, uint32 height);

    // 리소스 해제
    void ReleaseRenderTargets();

    // ========================================================================
    // DirectX 리소스
    // ========================================================================

    // 디바이스 & 컨텍스트
    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11DeviceContext> m_context;
    D3D_FEATURE_LEVEL m_featureLevel = D3D_FEATURE_LEVEL_11_0;

    // 스왑체인
    ComPtr<IDXGISwapChain> m_swapChain;

    // 렌더 타겟
    ComPtr<ID3D11RenderTargetView> m_renderTargetView;

    // 깊이/스텐실
    ComPtr<ID3D11Texture2D> m_depthStencilBuffer;
    ComPtr<ID3D11DepthStencilView> m_depthStencilView;

    // 설정
    uint32 m_width = 0;
    uint32 m_height = 0;
    bool m_vsync = true;
};
