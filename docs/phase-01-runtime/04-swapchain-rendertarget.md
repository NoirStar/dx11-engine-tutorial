# 스왑체인과 렌더타겟

## 📋 개요

스왑체인의 백버퍼를 렌더 타겟으로 사용하는 방법을 배웁니다.
화면에 무언가를 그리기 위한 필수 단계입니다.

---

## 1. 렌더 타겟 뷰 (Render Target View)

### 1.1 개념

```
┌─────────────────────────────────────────────────────────────┐
│  SwapChain                                                  │
│  ┌───────────────────────────────────────────────────────┐ │
│  │  Back Buffer (ID3D11Texture2D)                        │ │
│  │  ═══════════════════════════════════════════════════  │ │
│  │           ↓                                           │ │
│  │  Render Target View (ID3D11RenderTargetView)          │ │
│  │  ───────────────────────────────────────────────────  │ │
│  │  "이 텍스처를 렌더 타겟으로 사용하겠다"                 │ │
│  └───────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────┘
```

**View**란?
- 리소스(텍스처, 버퍼)를 **특정 용도로 해석**하는 방법
- 같은 텍스처를 렌더 타겟으로도, 쉐이더 리소스로도 사용 가능

### 1.2 생성 과정

```cpp
// 1. 스왑 체인에서 백버퍼 얻기
ComPtr<ID3D11Texture2D> backBuffer;
HRESULT hr = m_swapChain->GetBuffer(
    0,                              // 버퍼 인덱스 (0 = 백버퍼)
    IID_PPV_ARGS(&backBuffer)       // 출력
);

// 2. 렌더 타겟 뷰 생성
hr = m_device->CreateRenderTargetView(
    backBuffer.Get(),              // 원본 리소스
    nullptr,                       // 뷰 설명 (nullptr = 기본)
    m_renderTargetView.GetAddressOf()
);
// backBuffer는 여기서 자동 해제 가능 (RTV가 참조 유지)
```

### 1.3 렌더 타겟 바인딩

```cpp
// Output Merger에 렌더 타겟 설정
ID3D11RenderTargetView* rtvs[] = { m_renderTargetView.Get() };
m_context->OMSetRenderTargets(
    1,                  // 렌더 타겟 개수
    rtvs,               // 렌더 타겟 배열
    nullptr             // 깊이 스텐실 뷰 (나중에)
);
```

---

## 2. 뷰포트 (Viewport)

### 2.1 개념

렌더 타겟의 **어느 영역에 그릴지** 정의:

```
렌더 타겟 (1280 x 720)
┌─────────────────────────────────────────────────────────┐
│                                                         │
│    ┌───────────────────────────────────────────────┐   │
│    │              Viewport                         │   │
│    │         (실제 렌더링 영역)                     │   │
│    │                                               │   │
│    └───────────────────────────────────────────────┘   │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

### 2.2 설정

```cpp
D3D11_VIEWPORT viewport = {};
viewport.TopLeftX = 0.0f;
viewport.TopLeftY = 0.0f;
viewport.Width = static_cast<float>(width);
viewport.Height = static_cast<float>(height);
viewport.MinDepth = 0.0f;  // 깊이 범위 [0, 1]
viewport.MaxDepth = 1.0f;

m_context->RSSetViewports(1, &viewport);
```

### 2.3 다중 뷰포트 (분할 화면)

```cpp
// 2인 플레이어 분할 화면
D3D11_VIEWPORT viewports[2] = {};

// 왼쪽 절반
viewports[0].TopLeftX = 0.0f;
viewports[0].Width = width / 2.0f;
viewports[0].Height = height;
// ...

// 오른쪽 절반
viewports[1].TopLeftX = width / 2.0f;
viewports[1].Width = width / 2.0f;
viewports[1].Height = height;
// ...

m_context->RSSetViewports(2, viewports);
```

---

## 3. 화면 클리어 (Clear)

### 3.1 렌더 타겟 클리어

```cpp
// 배경색 (R, G, B, A)
float clearColor[4] = { 0.0f, 0.2f, 0.4f, 1.0f };  // 어두운 파란색

m_context->ClearRenderTargetView(
    m_renderTargetView.Get(),
    clearColor
);
```

### 3.2 프레임 시작에 항상 클리어

```cpp
void Graphics::BeginFrame() {
    float clearColor[4] = { 0.0f, 0.2f, 0.4f, 1.0f };
    m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
    
    // 깊이 버퍼도 클리어 (있다면)
    // m_context->ClearDepthStencilView(m_depthStencilView.Get(), 
    //                                   D3D11_CLEAR_DEPTH, 1.0f, 0);
}
```

---

## 4. Present (화면 표시)

### 4.1 기본 호출

```cpp
void Graphics::EndFrame() {
    // SyncInterval: VSync 간격
    //   0 = VSync 끔 (가능한 빠르게)
    //   1 = 60Hz 모니터면 60 FPS
    //   2 = 30 FPS
    UINT syncInterval = 1;
    
    // Flags: 추가 옵션
    UINT presentFlags = 0;
    
    HRESULT hr = m_swapChain->Present(syncInterval, presentFlags);
    
    // 디바이스 분실 체크
    if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
        // 디바이스 재생성 필요
        HandleDeviceLost();
    }
}
```

### 4.2 가변 주사율 (VRR) 지원

G-Sync / FreeSync 모니터:

```cpp
// 스왑 체인 생성 시
swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;

// Present 시
if (m_vsyncEnabled) {
    m_swapChain->Present(1, 0);
} else {
    m_swapChain->Present(0, DXGI_PRESENT_ALLOW_TEARING);
}
```

---

## 5. 윈도우 리사이즈 처리

### 5.1 문제

윈도우 크기가 변하면:
- 스왑 체인 버퍼 크기가 맞지 않음
- 렌더 타겟 뷰가 유효하지 않음
- 뷰포트가 잘못됨

### 5.2 해결: ResizeBuffers

```cpp
void Graphics::OnResize(uint32_t width, uint32_t height) {
    if (width == 0 || height == 0) return;
    
    // 1. 기존 렌더 타겟 뷰 해제 (참조 카운트 0으로)
    m_context->OMSetRenderTargets(0, nullptr, nullptr);
    m_renderTargetView.Reset();
    
    // 2. 스왑 체인 버퍼 리사이즈
    HRESULT hr = m_swapChain->ResizeBuffers(
        0,                          // 버퍼 개수 유지
        width,
        height,
        DXGI_FORMAT_UNKNOWN,        // 포맷 유지
        0                           // 플래그
    );
    
    if (FAILED(hr)) {
        // 에러 처리
        return;
    }
    
    // 3. 새 렌더 타겟 뷰 생성
    ComPtr<ID3D11Texture2D> backBuffer;
    m_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, 
                                      m_renderTargetView.GetAddressOf());
    
    // 4. 뷰포트 업데이트
    m_viewport.Width = static_cast<float>(width);
    m_viewport.Height = static_cast<float>(height);
    
    // 5. 깊이 버퍼도 재생성 (있다면)
    CreateDepthStencilBuffer(width, height);
    
    // 6. 렌더 타겟 다시 바인딩
    m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), 
                                   m_depthStencilView.Get());
    m_context->RSSetViewports(1, &m_viewport);
    
    m_width = width;
    m_height = height;
}
```

### 5.3 Window 콜백 연결

```cpp
// Application에서
m_window->SetResizeCallback([this](uint32_t w, uint32_t h) {
    m_graphics->OnResize(w, h);
});
```

---

## 6. 깊이 스텐실 버퍼 (Depth Stencil Buffer)

### 6.1 왜 필요한가?

**깊이 테스트**: 가까운 물체가 먼 물체를 가리도록

```
깊이 버퍼 없이:              깊이 버퍼 있으면:
     ┌──────┐                    ┌──────┐
     │ 멀리 │                    │      │
  ┌──┴──────┴──┐              ┌──┴──────┴──┐
  │ 가까이     │              │ 가까이     │
  └────────────┘              └────────────┘
   먼 게 위에 그려짐           가까운 게 위에!
```

### 6.2 깊이 버퍼 생성

```cpp
void Graphics::CreateDepthStencilBuffer(uint32_t width, uint32_t height) {
    // 1. 깊이 스텐실 텍스처 생성
    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = width;
    depthDesc.Height = height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;  // 24비트 깊이 + 8비트 스텐실
    depthDesc.SampleDesc.Count = 1;
    depthDesc.SampleDesc.Quality = 0;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    
    ComPtr<ID3D11Texture2D> depthStencilBuffer;
    m_device->CreateTexture2D(&depthDesc, nullptr, &depthStencilBuffer);
    
    // 2. 깊이 스텐실 뷰 생성
    D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
    dsvDesc.Format = depthDesc.Format;
    dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    dsvDesc.Texture2D.MipSlice = 0;
    
    m_device->CreateDepthStencilView(depthStencilBuffer.Get(), &dsvDesc,
                                      m_depthStencilView.GetAddressOf());
}
```

### 6.3 깊이 버퍼 클리어

```cpp
m_context->ClearDepthStencilView(
    m_depthStencilView.Get(),
    D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,  // 클리어 대상
    1.0f,   // 깊이 초기값 (1.0 = 가장 멀리)
    0       // 스텐실 초기값
);
```

### 6.4 렌더 타겟과 함께 바인딩

```cpp
m_context->OMSetRenderTargets(
    1,
    m_renderTargetView.GetAddressOf(),
    m_depthStencilView.Get()  // 깊이 버퍼 추가!
);
```

---

## 7. 전체 프레임 흐름

```cpp
void Graphics::BeginFrame() {
    // 클리어
    float clearColor[4] = { 0.0f, 0.2f, 0.4f, 1.0f };
    m_context->ClearRenderTargetView(m_renderTargetView.Get(), clearColor);
    m_context->ClearDepthStencilView(m_depthStencilView.Get(),
                                      D3D11_CLEAR_DEPTH, 1.0f, 0);
    
    // 렌더 타겟 바인딩
    m_context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(),
                                   m_depthStencilView.Get());
    m_context->RSSetViewports(1, &m_viewport);
}

void Graphics::EndFrame() {
    m_swapChain->Present(m_vsyncEnabled ? 1 : 0, 0);
}

// 사용
void Application::OnRender() {
    m_graphics->BeginFrame();
    
    // 여기서 렌더링 수행
    
    m_graphics->EndFrame();
}
```

---

## 8. Graphics 클래스 설계

### 8.1 기본 구조

```cpp
class Graphics {
public:
    struct Desc {
        HWND hwnd;
        uint32_t width;
        uint32_t height;
        bool vsync = true;
    };
    
    explicit Graphics(const Desc& desc);
    ~Graphics();
    
    // 프레임 제어
    void BeginFrame();
    void BeginFrame(float r, float g, float b);  // 색상 지정
    void EndFrame();
    
    // 리사이즈
    void OnResize(uint32_t width, uint32_t height);
    
    // 접근자
    ID3D11Device* GetDevice() const { return m_device.Get(); }
    ID3D11DeviceContext* GetContext() const { return m_context.Get(); }
    
    uint32_t GetWidth() const { return m_width; }
    uint32_t GetHeight() const { return m_height; }
    float GetAspectRatio() const { 
        return static_cast<float>(m_width) / m_height; 
    }
    
    void SetVSync(bool enabled) { m_vsyncEnabled = enabled; }

private:
    void CreateDeviceAndSwapChain(HWND hwnd);
    void CreateRenderTargetView();
    void CreateDepthStencilBuffer(uint32_t width, uint32_t height);
    
    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11DeviceContext> m_context;
    ComPtr<IDXGISwapChain> m_swapChain;
    ComPtr<ID3D11RenderTargetView> m_renderTargetView;
    ComPtr<ID3D11DepthStencilView> m_depthStencilView;
    
    D3D11_VIEWPORT m_viewport = {};
    uint32_t m_width = 0;
    uint32_t m_height = 0;
    bool m_vsyncEnabled = true;
};
```

---

## ✅ 구현 체크리스트

- [ ] 스왑 체인에서 백버퍼 얻기 (GetBuffer)
- [ ] 렌더 타겟 뷰 생성 (CreateRenderTargetView)
- [ ] 뷰포트 설정 (RSSetViewports)
- [ ] BeginFrame에서 클리어
- [ ] EndFrame에서 Present
- [ ] 리사이즈 처리 (ResizeBuffers)
- [ ] 깊이 스텐실 버퍼 생성
- [ ] 깊이 스텐실 뷰 생성 및 바인딩

---

## 🔗 다음 문서

[프레임 타이밍](05-frame-timing.md)으로 이동하세요.
