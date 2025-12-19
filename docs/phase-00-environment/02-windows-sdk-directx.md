# Windows SDK와 DirectX 11

## 📋 개요

DirectX는 Windows에서 게임과 멀티미디어 애플리케이션을 개발하기 위한 API 집합입니다.
DirectX 11은 Windows SDK에 포함되어 있어 별도 설치가 필요 없습니다.

---

## 1. DirectX의 역사와 버전 이해

### 1.1 DirectX 버전별 특징

| 버전 | 출시년도 | 특징 |
|------|----------|------|
| DX9 | 2002 | 고정 파이프라인, 쉐이더 모델 2.0 |
| DX10 | 2006 | Vista 전용, 통합 쉐이더 아키텍처 |
| **DX11** | 2009 | 테셀레이션, 컴퓨트 쉐이더, 현재도 많이 사용 |
| DX12 | 2015 | 저수준 API, 멀티스레드 최적화 |

### 1.2 왜 DX11을 배우는가?

1. **균형 잡힌 추상화**: DX12보다 진입 장벽이 낮음
2. **현업에서 여전히 사용**: 많은 게임이 DX11 기반
3. **학습 효율**: 그래픽스 개념을 익히기에 최적
4. **DX12 전환 준비**: DX11을 이해하면 DX12 학습이 쉬움

---

## 2. Windows SDK 확인 및 설정

### 2.1 설치 확인

Windows SDK가 제대로 설치되었는지 확인합니다:

**방법 1: Visual Studio에서 확인**
1. 프로젝트 속성 열기
2. 구성 속성 → 일반
3. "Windows SDK 버전" 확인

**방법 2: 파일 시스템 확인**
```
C:\Program Files (x86)\Windows Kits\10\Include\10.0.22621.0\
├── shared/    # 공유 헤더
├── um/        # 사용자 모드 헤더 (d3d11.h 등)
├── ucrt/      # C 런타임
└── winrt/     # WinRT 헤더
```

### 2.2 SDK 버전 선택

| 버전 | 권장 여부 | 비고 |
|------|-----------|------|
| 10.0.22621.0 | ✅ 권장 | Windows 11 SDK |
| 10.0.19041.0 | ⚠️ 가능 | Windows 10 2004 |
| 10.0.17763.0 이하 | ❌ 비권장 | 일부 기능 누락 가능 |

---

## 3. DirectX 11 헤더와 라이브러리

### 3.1 필요한 헤더 파일

```cpp
// 핵심 DirectX 11 헤더
#include <d3d11.h>      // Direct3D 11 메인 API
#include <dxgi.h>       // DirectX Graphics Infrastructure
#include <d3dcompiler.h> // 쉐이더 컴파일

// 수학 라이브러리 (선택)
#include <DirectXMath.h> // SIMD 최적화된 수학 라이브러리
```

### 3.2 필요한 라이브러리 파일

**프로젝트 속성 → 링커 → 입력 → 추가 종속성**:

```
d3d11.lib
dxgi.lib
d3dcompiler.lib
dxguid.lib
```

### 3.3 프로젝트 설정 방법

```cpp
// 또는 코드에서 pragma로 링크 (권장하지 않지만 가능)
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
```

---

## 4. DirectX 11 구성 요소

### 4.1 주요 인터페이스

DirectX 11에서 가장 많이 사용하는 인터페이스들:

```
ID3D11Device
├── 리소스 생성 담당
├── 버퍼, 텍스처, 쉐이더 등 생성
└── 스레드 안전 (멀티스레드에서 사용 가능)

ID3D11DeviceContext
├── 렌더링 명령 실행 담당
├── Draw 호출, 상태 설정
└── Immediate Context: 즉시 실행
└── Deferred Context: 명령 기록 후 나중에 실행

IDXGISwapChain
├── 프론트/백 버퍼 관리
├── 화면에 표시 (Present)
└── 창 크기 변경 처리
```

### 4.2 개념 다이어그램

```
┌─────────────────────────────────────────────────────────────┐
│                        Application                           │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                    Direct3D 11 API                          │
│  ┌──────────────┐  ┌────────────────┐  ┌────────────────┐  │
│  │  ID3D11Device │  │ID3D11Context   │  │IDXGISwapChain  │  │
│  │  (리소스 생성) │  │(렌더링 명령)   │  │(화면 표시)     │  │
│  └──────────────┘  └────────────────┘  └────────────────┘  │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                      GPU Driver                             │
└─────────────────────────────────────────────────────────────┘
                              │
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                         GPU                                 │
└─────────────────────────────────────────────────────────────┘
```

---

## 5. COM 인터페이스 기초

### 5.1 COM이란?

**COM (Component Object Model)**은 Microsoft의 바이너리 인터페이스 표준입니다.
DirectX의 모든 인터페이스는 COM 기반입니다.

### 5.2 핵심 규칙

```cpp
// 1. 인터페이스는 항상 포인터로 사용
ID3D11Device* pDevice = nullptr;

// 2. 생성 후 사용이 끝나면 반드시 Release()
pDevice->Release();

// 3. 참조 카운트 관리
pDevice->AddRef();  // 참조 증가 (필요시)
pDevice->Release(); // 참조 감소
```

### 5.3 스마트 포인터 사용 (권장)

```cpp
#include <wrl/client.h>  // Windows Runtime C++ Template Library

using Microsoft::WRL::ComPtr;

// ComPtr 사용 예시
ComPtr<ID3D11Device> pDevice;

// 자동으로 Release() 호출됨 - 메모리 누수 방지!
```

---

## 6. Feature Level 이해

### 6.1 Feature Level이란?

GPU가 지원하는 DirectX 기능 수준을 나타냅니다.

| Feature Level | 쉐이더 모델 | 주요 기능 |
|---------------|-------------|-----------|
| 11_1 | SM 5.0 | DX11 전체 기능 + 추가 |
| 11_0 | SM 5.0 | 테셀레이션, 컴퓨트 쉐이더 |
| 10_1 | SM 4.1 | Gather 명령어 |
| 10_0 | SM 4.0 | 기하 쉐이더 |
| 9_3 | SM 2.0 | DX9 호환 |

### 6.2 코드에서 확인

```cpp
D3D_FEATURE_LEVEL featureLevels[] = {
    D3D_FEATURE_LEVEL_11_1,
    D3D_FEATURE_LEVEL_11_0,
    D3D_FEATURE_LEVEL_10_1,
    D3D_FEATURE_LEVEL_10_0,
};

D3D_FEATURE_LEVEL actualLevel;
// D3D11CreateDevice에서 actualLevel을 받아옴
```

---

## 7. 디버그 레이어

### 7.1 디버그 레이어란?

DirectX 디버그 레이어는 개발 중 API 오용을 감지해줍니다.

### 7.2 활성화 방법

```cpp
UINT createDeviceFlags = 0;

#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

// D3D11CreateDevice에서 이 플래그 사용
```

### 7.3 디버그 출력 확인

Visual Studio의 **출력 창**에서 DirectX 관련 경고/에러를 확인할 수 있습니다.

---

## ✅ 체크리스트

- [ ] Windows SDK 10.0.22621.0 이상 설치 확인
- [ ] DirectX 헤더 위치 확인
- [ ] 필요한 라이브러리 목록 숙지
- [ ] COM 인터페이스 개념 이해
- [ ] Feature Level 개념 이해
- [ ] 디버그 레이어 개념 이해

---

## 🔗 다음 문서

[Win32 프로젝트 이해](03-win32-project.md)로 이동하세요.
