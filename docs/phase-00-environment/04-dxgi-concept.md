# DXGI (DirectX Graphics Infrastructure) 개념

## 📋 개요

DXGI는 DirectX 그래픽스 API의 기반 인프라입니다.
그래픽 어댑터, 출력 장치, 스왑 체인 등을 관리합니다.

---

## 1. DXGI란?

### 1.1 DXGI의 역할

```
┌─────────────────────────────────────────────────────────────┐
│                        Application                           │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                    Direct3D 11                              │
│              (렌더링 명령, 리소스 관리)                      │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                        DXGI                                 │
│  ┌────────────┐  ┌────────────┐  ┌────────────────────────┐│
│  │ Adapters   │  │ Outputs    │  │ Swap Chains            ││
│  │ (GPU 열거) │  │ (모니터)   │  │ (버퍼 교환)            ││
│  └────────────┘  └────────────┘  └────────────────────────┘│
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                      GPU Hardware                           │
└─────────────────────────────────────────────────────────────┘
```

### 1.2 DXGI가 담당하는 것

1. **어댑터 열거**: 시스템의 모든 GPU 탐색
2. **출력 장치 관리**: 모니터 정보, 해상도
3. **스왑 체인**: 프론트/백 버퍼 교환
4. **표면 형식**: 픽셀 포맷 정의
5. **전체화면 전환**: 윈도우 ↔ 전체화면

---

## 2. DXGI 인터페이스 계층

### 2.1 주요 인터페이스

```
IDXGIFactory
├── 스왑 체인 생성
├── 어댑터 열거
└── IDXGIFactory1, IDXGIFactory2, ... (버전업)

IDXGIAdapter
├── GPU를 나타냄
├── 비디오 메모리 정보
└── 출력 장치 열거

IDXGIOutput
├── 모니터를 나타냄
├── 지원 해상도 열거
└── 전체화면 전환

IDXGISwapChain
├── 버퍼 교환 담당
├── Present() 호출
└── 백버퍼 접근
```

### 2.2 버전 관계

| 인터페이스 | DX 버전 | 추가 기능 |
|------------|---------|-----------|
| IDXGIFactory | DX10 | 기본 |
| IDXGIFactory1 | DX10.1 | EnumAdapters1 |
| IDXGIFactory2 | DX11.1 | CreateSwapChainForHwnd |
| IDXGIFactory4 | DX12 | WARP 어댑터 |
| IDXGIFactory6 | Win10 | GPU 선호도 |

---

## 3. 스왑 체인 (Swap Chain)

### 3.1 더블 버퍼링

```
시간 →
                                
프레임 1   ┌──────────────────┐
렌더링 →   │   백 버퍼        │ ← GPU가 여기에 그림
           └──────────────────┘
                    │
                    ▼ Present()
           ┌──────────────────┐
화면 표시 →│   프론트 버퍼    │ ← 화면에 보이는 것
           └──────────────────┘
                    │
프레임 2            ▼ (버퍼 교환)
렌더링 →   ┌──────────────────┐
           │   백 버퍼        │ ← 이전 프론트가 백이 됨
           └──────────────────┘
```

### 3.2 트리플 버퍼링

```
┌──────────┐   ┌──────────┐   ┌──────────┐
│ 백버퍼 1 │ → │ 백버퍼 2 │ → │ 프론트   │ → 화면
└──────────┘   └──────────┘   └──────────┘
     ↑                              │
     └──────────────────────────────┘
```

**장점**: CPU/GPU 동시 작업 최적화, 스터터링 감소
**단점**: 메모리 사용량 증가, 입력 지연 증가

### 3.3 스왑 체인 생성

```cpp
DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
swapChainDesc.BufferCount = 2;  // 더블 버퍼링
swapChainDesc.BufferDesc.Width = 1280;
swapChainDesc.BufferDesc.Height = 720;
swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
swapChainDesc.OutputWindow = hwnd;
swapChainDesc.SampleDesc.Count = 1;   // 멀티샘플링 없음
swapChainDesc.SampleDesc.Quality = 0;
swapChainDesc.Windowed = TRUE;
swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
```

### 3.4 SwapEffect 옵션

| 옵션 | 설명 | 권장 |
|------|------|------|
| DXGI_SWAP_EFFECT_DISCARD | 레거시, 내용 버림 | ❌ |
| DXGI_SWAP_EFFECT_SEQUENTIAL | 레거시, 순차 | ❌ |
| DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL | 플립 모델, 순차 | ⚠️ |
| DXGI_SWAP_EFFECT_FLIP_DISCARD | 플립 모델, 버림 | ✅ 권장 |

**플립 모델 장점**:
- 더 효율적인 메모리 사용
- 더 낮은 레이턴시
- Windows 합성기와 더 나은 통합

---

## 4. 픽셀 포맷 (DXGI_FORMAT)

### 4.1 주요 포맷

| 포맷 | 설명 | 용도 |
|------|------|------|
| DXGI_FORMAT_R8G8B8A8_UNORM | 8비트×4, 정규화 | 일반 텍스처, 렌더타겟 |
| DXGI_FORMAT_B8G8R8A8_UNORM | BGRA 순서 | GDI 호환 필요시 |
| DXGI_FORMAT_R32G32B32A32_FLOAT | 32비트 float×4 | HDR, 정밀 계산 |
| DXGI_FORMAT_R16G16_FLOAT | 16비트 float×2 | 노멀맵 |
| DXGI_FORMAT_D24_UNORM_S8_UINT | 24비트 깊이 + 8비트 스텐실 | 깊이 버퍼 |
| DXGI_FORMAT_D32_FLOAT | 32비트 float 깊이 | 정밀 깊이 버퍼 |

### 4.2 포맷 이름 규칙

```
DXGI_FORMAT_R8G8B8A8_UNORM
            │││││││  │
            │││││││  └── 타입 (UNORM, SNORM, FLOAT, UINT, etc.)
            ││││││└───── Alpha 8비트
            │││││└────── Blue 8비트
            ││││└─────── Green 8비트
            │││└──────── Red 8비트
            └└└───────── 채널 순서
```

| 타입 | 의미 |
|------|------|
| UNORM | Unsigned Normalized (0.0 ~ 1.0) |
| SNORM | Signed Normalized (-1.0 ~ 1.0) |
| UINT | Unsigned Integer |
| SINT | Signed Integer |
| FLOAT | Floating Point |
| TYPELESS | 타입 없음 (뷰에서 지정) |

---

## 5. 어댑터 열거

### 5.1 시스템의 GPU 찾기

```cpp
ComPtr<IDXGIFactory1> factory;
CreateDXGIFactory1(IID_PPV_ARGS(&factory));

UINT i = 0;
ComPtr<IDXGIAdapter1> adapter;
while (factory->EnumAdapters1(i, &adapter) != DXGI_ERROR_NOT_FOUND)
{
    DXGI_ADAPTER_DESC1 desc;
    adapter->GetDesc1(&desc);
    
    // desc.Description: GPU 이름 (예: "NVIDIA GeForce RTX 3080")
    // desc.DedicatedVideoMemory: 비디오 메모리 크기
    // desc.Flags: 소프트웨어 어댑터 여부 등
    
    ++i;
}
```

### 5.2 어댑터 선택 전략

```cpp
// 1. 가장 많은 비디오 메모리를 가진 어댑터 선택
// 2. 특정 벤더 선호 (NVIDIA, AMD)
// 3. 사용자 설정에 따라 선택
```

---

## 6. 전체화면 처리

### 6.1 전체화면 전환

```cpp
// 전체화면으로
swapChain->SetFullscreenState(TRUE, nullptr);

// 창 모드로
swapChain->SetFullscreenState(FALSE, nullptr);
```

### 6.2 Alt+Enter 처리

기본적으로 DXGI가 Alt+Enter를 가로채서 전체화면 전환을 합니다.
이를 비활성화하려면:

```cpp
factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER);
```

### 6.3 전체화면 주의사항

1. 리소스 해제 순서 중요
2. 전환 전 백버퍼 해제 필요
3. WM_SIZE 메시지 처리 필요

---

## 7. VSync와 Present

### 7.1 Present 함수

```cpp
// SyncInterval: VSync 간격
// 0 = VSync 끔 (가능한 빠르게)
// 1 = 60Hz 모니터면 60 FPS
// 2 = 30 FPS
// n = (refresh rate / n) FPS

UINT syncInterval = 1;  // VSync 켬
UINT flags = 0;

swapChain->Present(syncInterval, flags);
```

### 7.2 Present Flags

| 플래그 | 설명 |
|--------|------|
| 0 | 일반 Present |
| DXGI_PRESENT_TEST | 테스트만 (실제로 Present 안함) |
| DXGI_PRESENT_DO_NOT_SEQUENCE | 프레임 통계 무시 |
| DXGI_PRESENT_ALLOW_TEARING | 티어링 허용 (가변 주사율) |

### 7.3 가변 주사율 (VRR) 지원

G-Sync / FreeSync 지원을 위해:

```cpp
// 스왑 체인 생성 시
swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;

// Present 시
swapChain->Present(0, DXGI_PRESENT_ALLOW_TEARING);
```

---

## 8. 윈도우 리사이즈 처리

### 8.1 리사이즈 시 해야 할 일

```cpp
void OnResize(UINT width, UINT height)
{
    // 1. 기존 렌더 타겟 뷰 해제
    renderTargetView.Reset();
    
    // 2. 스왑 체인 버퍼 리사이즈
    swapChain->ResizeBuffers(
        0,                    // 버퍼 개수 유지
        width,
        height,
        DXGI_FORMAT_UNKNOWN,  // 포맷 유지
        0                     // 플래그
    );
    
    // 3. 새 백버퍼로 렌더 타겟 뷰 재생성
    ComPtr<ID3D11Texture2D> backBuffer;
    swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    device->CreateRenderTargetView(backBuffer.Get(), nullptr, &renderTargetView);
    
    // 4. 뷰포트 업데이트
    // ...
}
```

---

## ✅ 체크리스트

- [ ] DXGI의 역할과 위치 이해
- [ ] 스왑 체인과 더블 버퍼링 개념 이해
- [ ] DXGI_FORMAT 읽는 법 숙지
- [ ] Present와 VSync 관계 이해
- [ ] 윈도우 리사이즈 처리 방법 이해

---

## 🔗 다음 문서

[RenderDoc 사용법](05-renderdoc.md)으로 이동하세요.
