#include "Graphics.h"
#include <array>
#include <stdexcept>

// ============================================================================
// 생성자
// ============================================================================
Graphics::Graphics(const Desc &desc) : m_width(desc.width), m_height(desc.height), m_vsync(desc.vsync)
{
    // TODO: DirectX 초기화 순서
    // 1. Device & Context 생성
    // 2. SwapChain 생성
    // 3. RenderTargetView 생성
    // 4. DepthStencilView 생성
    // 5. Viewport 설정

    CreateDeviceAndContext(desc.debug);
    CreateSwapChain(desc.hwnd, desc.width, desc.height);
    CreateRenderTargetView();
    CreateDepthStencilView(desc.width, desc.height);
    SetViewport(desc.width, desc.height);
}

// ============================================================================
// 소멸자
// ============================================================================
Graphics::~Graphics()
{
    // ComPtr이 자동으로 Release 호출하므로 특별한 처리 불필요
    // 힌트: 디버그 빌드에서는 풀스크린 모드 해제 권장
    //       m_swapChain->SetFullscreenState(FALSE, nullptr);
}

// ============================================================================
// 프레임 시작
// ============================================================================
void Graphics::BeginFrame(const float clearColor[4])
{
    // TODO: 렌더 타겟 초기화
    //
    // 힌트: ClearRenderTargetView()로 화면 지우기
    // m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
    //
    // 힌트: ClearDepthStencilView()로 깊이 버퍼 초기화
    // m_context->ClearDepthStencilView(
    //     m_depthStencilView.Get(),
    //     D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
    //     1.0f,  // 깊이 초기값 (가장 멀리)
    //     0      // 스텐실 초기값
    // );

    // TODO: 렌더 타겟 바인딩
    // 힌트: OMSetRenderTargets()
    // m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());
}

// ============================================================================
// 프레임 종료
// ============================================================================
void Graphics::EndFrame()
{
    // TODO: Present 호출로 화면에 표시
    //
    // 힌트: VSync에 따른 SyncInterval 설정
    //   - VSync ON:  SyncInterval = 1 (60Hz 모니터에서 60 FPS 제한)
    //   - VSync OFF: SyncInterval = 0 (무제한 FPS)
    //
    // UINT syncInterval = m_vsync ? 1 : 0;
    // HRESULT hr = m_swapChain->Present(syncInterval, 0);
    //
    // 힌트: DXGI_ERROR_DEVICE_REMOVED, DXGI_ERROR_DEVICE_RESET 처리
    // if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
    //     // 디바이스 재생성 필요 (고급 주제)
    // }
}

// ============================================================================
// 리사이즈 처리
// ============================================================================
void Graphics::Resize(uint32 width, uint32 height)
{
    if (width == 0 || height == 0)
        return;
    if (width == m_width && height == m_height)
        return;

    m_width = width;
    m_height = height;

    // TODO: 리사이즈 처리 순서
    //
    // 1. 기존 렌더 타겟 해제 (중요!)
    // 힌트: RTV/DSV 참조가 남아있으면 버퍼 크기 변경 실패
    // ReleaseRenderTargets();
    // m_context->OMSetRenderTargets(0, nullptr, nullptr);
    //
    // 2. 스왑체인 버퍼 크기 변경
    // 힌트: ResizeBuffers() 사용
    // HRESULT hr = m_swapChain->ResizeBuffers(
    //     0,                          // 버퍼 수 유지
    //     width, height,              // 새 크기
    //     DXGI_FORMAT_UNKNOWN,        // 포맷 유지
    //     0                           // 플래그
    // );
    // THROW_IF_FAILED(hr);
    //
    // 3. 렌더 타겟 재생성
    // CreateRenderTargetView();
    // CreateDepthStencilView(width, height);
    //
    // 4. 뷰포트 업데이트
    // SetViewport(width, height);
}

// ============================================================================
// 렌더 타겟 해제
// ============================================================================
void Graphics::ReleaseRenderTargets()
{
    m_renderTargetView.Reset();
    m_depthStencilView.Reset();
    m_depthStencilBuffer.Reset();
}

// ============================================================================
// 뷰포트 설정
// ============================================================================
void Graphics::SetViewport(uint32 width, uint32 height)
{
    // TODO: D3D11_VIEWPORT 설정
    //
    // D3D11_VIEWPORT viewport = {};
    // viewport.TopLeftX = 0.0f;
    // viewport.TopLeftY = 0.0f;
    // viewport.Width = static_cast<float>(width);
    // viewport.Height = static_cast<float>(height);
    // viewport.MinDepth = 0.0f;
    // viewport.MaxDepth = 1.0f;
    //
    // m_context->RSSetViewports(1, &viewport);
}

// ============================================================================
// Device & Context 생성
// ============================================================================
void Graphics::CreateDeviceAndContext(bool debug)
{
    // TODO: D3D11CreateDevice 호출
    //
    // 힌트: 피쳐 레벨 배열 (우선순위 순)
    // constexpr std::array featureLevels = {
    //     D3D_FEATURE_LEVEL_11_1,
    //     D3D_FEATURE_LEVEL_11_0,
    //     D3D_FEATURE_LEVEL_10_1,
    //     D3D_FEATURE_LEVEL_10_0,
    // };
    //
    // 힌트: 디버그 플래그
    // UINT createFlags = 0;
    // if (debug) {
    //     createFlags |= D3D11_CREATE_DEVICE_DEBUG;
    // }
    //
    // 힌트: D3D11CreateDevice 호출
    // HRESULT hr = D3D11CreateDevice(
    //     nullptr,                        // 어댑터 (nullptr = 기본)
    //     D3D_DRIVER_TYPE_HARDWARE,       // 드라이버 타입
    //     nullptr,                        // 소프트웨어 래스터라이저
    //     createFlags,                    // 플래그
    //     featureLevels.data(),           // 피쳐 레벨 배열
    //     static_cast<UINT>(featureLevels.size()),
    //     D3D11_SDK_VERSION,              // SDK 버전
    //     &m_device,                      // [out] Device
    //     &m_featureLevel,                // [out] 실제 피쳐 레벨
    //     &m_context                      // [out] Immediate Context
    // );
    // THROW_IF_FAILED(hr);
}

// ============================================================================
// SwapChain 생성
// ============================================================================
void Graphics::CreateSwapChain(HWND hwnd, uint32 width, uint32 height)
{
    // TODO: DXGI Factory를 통한 SwapChain 생성
    //
    // 힌트 1: Device에서 DXGI Device 얻기
    // ComPtr<IDXGIDevice> dxgiDevice;
    // m_device->QueryInterface(IID_PPV_ARGS(&dxgiDevice));
    //
    // 힌트 2: DXGI Adapter 얻기
    // ComPtr<IDXGIAdapter> adapter;
    // dxgiDevice->GetAdapter(&adapter);
    //
    // 힌트 3: DXGI Factory 얻기
    // ComPtr<IDXGIFactory> factory;
    // adapter->GetParent(IID_PPV_ARGS(&factory));
    //
    // 힌트 4: SwapChain 설명자 설정
    // DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
    // swapChainDesc.BufferDesc.Width = width;
    // swapChainDesc.BufferDesc.Height = height;
    // swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    // swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
    // swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    // swapChainDesc.SampleDesc.Count = 1;       // 멀티샘플링 없음
    // swapChainDesc.SampleDesc.Quality = 0;
    // swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    // swapChainDesc.BufferCount = 2;            // 더블 버퍼링
    // swapChainDesc.OutputWindow = hwnd;
    // swapChainDesc.Windowed = TRUE;
    // swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;  // Windows 10+
    // swapChainDesc.Flags = 0;
    //
    // 힌트 5: SwapChain 생성
    // HRESULT hr = factory->CreateSwapChain(m_device.Get(), &swapChainDesc, &m_swapChain);
    // THROW_IF_FAILED(hr);
    //
    // 힌트 6: Alt+Enter 전체화면 전환 비활성화 (선택)
    // factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
}

// ============================================================================
// RenderTargetView 생성
// ============================================================================
void Graphics::CreateRenderTargetView()
{
    // TODO: SwapChain의 Back Buffer에서 RTV 생성
    //
    // 힌트 1: Back Buffer 텍스처 얻기
    // ComPtr<ID3D11Texture2D> backBuffer;
    // HRESULT hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    // THROW_IF_FAILED(hr);
    //
    // 힌트 2: RenderTargetView 생성
    // hr = m_device->CreateRenderTargetView(
    //     backBuffer.Get(),
    //     nullptr,                    // 기본 설명자 사용
    //     &m_renderTargetView
    // );
    // THROW_IF_FAILED(hr);
}

// ============================================================================
// DepthStencilView 생성
// ============================================================================
void Graphics::CreateDepthStencilView(uint32 width, uint32 height)
{
    // TODO: 깊이 버퍼 텍스처 및 DSV 생성
    //
    // 힌트 1: 깊이 버퍼 텍스처 설명자
    // D3D11_TEXTURE2D_DESC depthDesc = {};
    // depthDesc.Width = width;
    // depthDesc.Height = height;
    // depthDesc.MipLevels = 1;
    // depthDesc.ArraySize = 1;
    // depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;  // 24비트 깊이 + 8비트 스텐실
    // depthDesc.SampleDesc.Count = 1;
    // depthDesc.SampleDesc.Quality = 0;
    // depthDesc.Usage = D3D11_USAGE_DEFAULT;
    // depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    // depthDesc.CPUAccessFlags = 0;
    // depthDesc.MiscFlags = 0;
    //
    // 힌트 2: 텍스처 생성
    // HRESULT hr = m_device->CreateTexture2D(&depthDesc, nullptr, &m_depthStencilBuffer);
    // THROW_IF_FAILED(hr);
    //
    // 힌트 3: DepthStencilView 생성
    // D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    // dsvDesc.Format = depthDesc.Format;
    // dsvDesc.ViewType = D3D11_DSV_DIMENSION_TEXTURE2D;
    // dsvDesc.Texture2D.MipSlice = 0;
    //
    // hr = m_device->CreateDepthStencilView(
    //     m_depthStencilBuffer.Get(),
    //     &dsvDesc,
    //     &m_depthStencilView
    // );
    // THROW_IF_FAILED(hr);
}
