# DX11 초기화 이해

## 📋 개요

DirectX 11 디바이스와 컨텍스트를 생성하는 과정을 이해합니다.
모든 DX11 렌더링의 시작점입니다.

---

## 1. 필요한 인터페이스

### 1.1 핵심 3가지

```
┌─────────────────────────────────────────────────────────────┐
│  ID3D11Device                                               │
│  ─────────────                                              │
│  • 리소스 생성 담당 (버퍼, 텍스처, 쉐이더)                    │
│  • 스레드 안전 (어디서든 호출 가능)                          │
│  • 한 번 생성하면 애플리케이션 수명 동안 유지                 │
└─────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────┐
│  ID3D11DeviceContext                                        │
│  ─────────────────                                          │
│  • 렌더링 명령 실행 담당                                     │
│  • Immediate Context: 즉시 실행, 메인 스레드에서 사용        │
│  • Deferred Context: 명령 기록, 나중에 실행 (멀티스레드)     │
└─────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────┐
│  IDXGISwapChain                                             │
│  ─────────────                                              │
│  • 프론트/백 버퍼 관리                                       │
│  • Present() 호출 = 화면에 표시                             │
│  • 윈도우와 연결됨                                          │
└─────────────────────────────────────────────────────────────┘
```

---

## 2. 초기화 순서

### 2.1 전체 흐름

```
1. Feature Level 배열 정의
        ↓
2. 디바이스 생성 플래그 설정
        ↓
3. D3D11CreateDevice 또는 D3D11CreateDeviceAndSwapChain 호출
        ↓
4. 스왑 체인 설정 (별도 생성 시)
        ↓
5. 렌더 타겟 뷰 생성
        ↓
6. 뷰포트 설정
        ↓
7. (선택) 깊이 스텐실 버퍼/뷰 생성
```

---

## 3. Feature Level

### 3.1 개념

GPU가 지원하는 DirectX 기능 수준:

```cpp
D3D_FEATURE_LEVEL featureLevels[] = {
    D3D_FEATURE_LEVEL_11_1,  // DX11.1 전체 기능
    D3D_FEATURE_LEVEL_11_0,  // DX11 기본
    D3D_FEATURE_LEVEL_10_1,
    D3D_FEATURE_LEVEL_10_0,
};
UINT numFeatureLevels = ARRAYSIZE(featureLevels);

D3D_FEATURE_LEVEL actualLevel;  // 실제 생성된 레벨
```

### 3.2 요청 순서

배열 앞에서부터 시도하여 지원되는 최고 레벨로 생성:

```
시도: 11_1 → 실패 → 11_0 → 성공! → actualLevel = 11_0
```

---

## 4. 디바이스 생성 플래그

### 4.1 주요 플래그

```cpp
UINT createDeviceFlags = 0;

#ifdef _DEBUG
    // 디버그 레이어 활성화 (개발 중 필수!)
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

// 다른 옵션들
// D3D11_CREATE_DEVICE_SINGLETHREADED  // 단일 스레드만 사용 시
// D3D11_CREATE_DEVICE_BGRA_SUPPORT    // Direct2D 호환 필요 시
```

### 4.2 디버그 레이어

- API 오용 감지
- 경고/에러 메시지 출력
- Visual Studio 출력 창에서 확인
- **릴리즈 빌드에서는 반드시 제거!** (성능 영향)

---

## 5. 디바이스 생성 방법

### 5.1 방법 1: D3D11CreateDeviceAndSwapChain (간단)

디바이스와 스왑 체인을 한 번에 생성:

```cpp
DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
swapChainDesc.BufferCount = 2;
swapChainDesc.BufferDesc.Width = width;
swapChainDesc.BufferDesc.Height = height;
swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
swapChainDesc.OutputWindow = hwnd;
swapChainDesc.SampleDesc.Count = 1;    // 멀티샘플링 없음
swapChainDesc.SampleDesc.Quality = 0;
swapChainDesc.Windowed = TRUE;
swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;

HRESULT hr = D3D11CreateDeviceAndSwapChain(
    nullptr,                    // 어댑터 (nullptr = 기본)
    D3D_DRIVER_TYPE_HARDWARE,   // 하드웨어 가속
    nullptr,                    // 소프트웨어 래스터라이저
    createDeviceFlags,          // 플래그
    featureLevels,              // 요청 Feature Level
    numFeatureLevels,
    D3D11_SDK_VERSION,          // 항상 이 값
    &swapChainDesc,             // 스왑 체인 설명
    m_swapChain.GetAddressOf(),
    m_device.GetAddressOf(),
    &actualLevel,
    m_context.GetAddressOf()
);
```

### 5.2 방법 2: 별도 생성 (더 유연)

```cpp
// 1. 디바이스만 먼저 생성
HRESULT hr = D3D11CreateDevice(
    nullptr,
    D3D_DRIVER_TYPE_HARDWARE,
    nullptr,
    createDeviceFlags,
    featureLevels,
    numFeatureLevels,
    D3D11_SDK_VERSION,
    m_device.GetAddressOf(),
    &actualLevel,
    m_context.GetAddressOf()
);

// 2. DXGI Factory 얻기
ComPtr<IDXGIDevice> dxgiDevice;
m_device.As(&dxgiDevice);

ComPtr<IDXGIAdapter> adapter;
dxgiDevice->GetAdapter(&adapter);

ComPtr<IDXGIFactory2> factory;
adapter->GetParent(IID_PPV_ARGS(&factory));

// 3. 스왑 체인 생성
DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
// ... 설정 ...

factory->CreateSwapChainForHwnd(
    m_device.Get(),
    hwnd,
    &swapChainDesc,
    nullptr,  // 전체 화면 설명
    nullptr,  // 출력 제한
    m_swapChain.GetAddressOf()
);
```

---

## 6. Driver Type

### 6.1 옵션들

| 타입 | 설명 | 성능 |
|------|------|------|
| D3D_DRIVER_TYPE_HARDWARE | 실제 GPU 사용 | ⭐최고 |
| D3D_DRIVER_TYPE_WARP | MS 소프트웨어 렌더러 | 중간 |
| D3D_DRIVER_TYPE_REFERENCE | 레퍼런스 (디버깅용) | 매우 느림 |
| D3D_DRIVER_TYPE_SOFTWARE | 사용자 제공 | - |

### 6.2 폴백 전략

```cpp
D3D_DRIVER_TYPE driverTypes[] = {
    D3D_DRIVER_TYPE_HARDWARE,
    D3D_DRIVER_TYPE_WARP,
    D3D_DRIVER_TYPE_REFERENCE,
};

for (auto driverType : driverTypes) {
    hr = D3D11CreateDevice(..., driverType, ...);
    if (SUCCEEDED(hr)) {
        break;
    }
}
```

---

## 7. 에러 처리

### 7.1 HRESULT 체크

```cpp
HRESULT hr = D3D11CreateDevice(...);

if (FAILED(hr)) {
    // 에러 처리
    throw std::runtime_error("디바이스 생성 실패");
}

// 또는 매크로 사용
#define THROW_IF_FAILED(hr) \
    if (FAILED(hr)) { \
        throw std::runtime_error("DirectX Error: " + std::to_string(hr)); \
    }

THROW_IF_FAILED(D3D11CreateDevice(...));
```

### 7.2 일반적인 에러

| HRESULT | 의미 |
|---------|------|
| E_INVALIDARG | 잘못된 인자 |
| E_OUTOFMEMORY | 메모리 부족 |
| DXGI_ERROR_DEVICE_REMOVED | GPU 분리됨 |
| DXGI_ERROR_DRIVER_INTERNAL_ERROR | 드라이버 문제 |

---

## 8. 디바이스 정보 확인

### 8.1 어댑터 정보

```cpp
ComPtr<IDXGIDevice> dxgiDevice;
m_device.As(&dxgiDevice);

ComPtr<IDXGIAdapter> adapter;
dxgiDevice->GetAdapter(&adapter);

DXGI_ADAPTER_DESC adapterDesc;
adapter->GetDesc(&adapterDesc);

// adapterDesc.Description: GPU 이름
// adapterDesc.DedicatedVideoMemory: 비디오 메모리
// adapterDesc.VendorId: 벤더 (NVIDIA, AMD, Intel)

std::wstring gpuName = adapterDesc.Description;
size_t vram = adapterDesc.DedicatedVideoMemory / (1024 * 1024);  // MB
```

### 8.2 Feature Level 확인

```cpp
D3D_FEATURE_LEVEL level = m_device->GetFeatureLevel();

const char* levelStr = "Unknown";
switch (level) {
    case D3D_FEATURE_LEVEL_11_1: levelStr = "11.1"; break;
    case D3D_FEATURE_LEVEL_11_0: levelStr = "11.0"; break;
    case D3D_FEATURE_LEVEL_10_1: levelStr = "10.1"; break;
    case D3D_FEATURE_LEVEL_10_0: levelStr = "10.0"; break;
}
```

---

## 9. 정리 (Cleanup)

### 9.1 ComPtr 사용 시

```cpp
class Graphics {
private:
    ComPtr<ID3D11Device> m_device;
    ComPtr<ID3D11DeviceContext> m_context;
    ComPtr<IDXGISwapChain> m_swapChain;
    // 소멸자에서 자동 Release
};
```

### 9.2 수동 관리 시 (권장하지 않음)

```cpp
// 역순으로 해제
if (m_context) m_context->ClearState();  // 상태 초기화
SafeRelease(m_renderTargetView);
SafeRelease(m_swapChain);
SafeRelease(m_context);
SafeRelease(m_device);
```

---

## 10. 디버그 이름 설정

### 10.1 리소스에 이름 붙이기

디버깅 도구(RenderDoc 등)에서 식별 용이:

```cpp
template<typename T>
void SetDebugName(T* resource, const std::string& name) {
#ifdef _DEBUG
    if (resource) {
        resource->SetPrivateData(WKPDID_D3DDebugObjectName, 
                                  static_cast<UINT>(name.size()), 
                                  name.c_str());
    }
#endif
}

// 사용
SetDebugName(m_device.Get(), "Main Device");
SetDebugName(vertexBuffer.Get(), "Player Vertex Buffer");
```

---

## ✅ 구현 체크리스트

- [ ] Feature Level 배열 정의
- [ ] 디바이스 생성 플래그 설정 (Debug 빌드에서 DEBUG 플래그)
- [ ] D3D11CreateDeviceAndSwapChain 호출
- [ ] HRESULT 에러 체크
- [ ] ComPtr로 인터페이스 관리
- [ ] 생성된 Feature Level 확인
- [ ] (선택) GPU 정보 로깅
- [ ] (선택) 디버그 이름 설정

---

## 🔗 다음 문서

[스왑체인과 렌더타겟](04-swapchain-rendertarget.md)으로 이동하세요.
