# 그래픽스 파이프라인 이해

## 📋 개요

GPU가 정점 데이터를 받아서 화면에 픽셀을 그리는 전체 과정을 이해합니다.
이것이 DirectX 11 렌더링의 핵심입니다.

---

## 1. 파이프라인 전체 흐름

```
┌─────────────────────────────────────────────────────────────────────┐
│                        Graphics Pipeline                            │
│                                                                     │
│  ┌───────────┐   ┌───────────┐   ┌───────────┐   ┌───────────┐    │
│  │   Input   │   │  Vertex   │   │   Hull    │   │Tessellator│    │
│  │ Assembler │ → │  Shader   │ → │  Shader   │ → │  (Fixed)  │    │
│  │   (IA)    │   │   (VS)    │   │   (HS)    │   │           │    │
│  └───────────┘   └───────────┘   └───────────┘   └───────────┘    │
│        │               │               │               │           │
│        ▼               ▼               ▼               ▼           │
│  ┌───────────┐   ┌───────────┐   ┌───────────┐   ┌───────────┐    │
│  │  Domain   │   │ Geometry  │   │  Stream   │   │Rasterizer │    │
│  │  Shader   │ → │  Shader   │ → │  Output   │ → │  (Fixed)  │    │
│  │   (DS)    │   │   (GS)    │   │   (SO)    │   │   (RS)    │    │
│  └───────────┘   └───────────┘   └───────────┘   └───────────┘    │
│        │               │               │               │           │
│        ▼               ▼               ▼               ▼           │
│  ┌───────────┐   ┌───────────┐                                     │
│  │   Pixel   │   │  Output   │                                     │
│  │  Shader   │ → │  Merger   │ → 화면 출력                          │
│  │   (PS)    │   │   (OM)    │                                     │
│  └───────────┘   └───────────┘                                     │
│                                                                     │
│  ■ 프로그래밍 가능 (Shader)                                          │
│  □ 고정 기능 (Fixed Function)                                       │
└─────────────────────────────────────────────────────────────────────┘
```

---

## 2. Input Assembler (IA)

### 2.1 역할

정점(Vertex) 데이터와 인덱스(Index) 데이터를 GPU로 읽어들입니다.

```
입력                          출력
───────────────────           ───────────────────
Vertex Buffer ──┐             조립된 기본 도형
                ├──→ IA ──→   (삼각형, 선, 점)
Index Buffer  ──┘             
Input Layout  ──┘             
```

### 2.2 Vertex Buffer

정점의 속성(위치, 색상, UV 등)을 저장:

```cpp
struct Vertex {
    XMFLOAT3 position;  // 위치
    XMFLOAT3 normal;    // 법선
    XMFLOAT2 texCoord;  // 텍스처 좌표
    XMFLOAT4 color;     // 색상
};
```

### 2.3 Index Buffer

정점을 재사용하여 도형 정의:

```
정점 배열:               인덱스 배열:
[0] ───────┐             [0, 1, 2]  ← 첫 번째 삼각형
[1] ───────┤             [0, 2, 3]  ← 두 번째 삼각형
[2] ───────┤
[3] ───────┘

사각형을 6개 대신 4개 정점으로 표현!
```

### 2.4 Primitive Topology

정점을 어떻게 연결할지:

| 토폴로지 | 설명 |
|----------|------|
| POINTLIST | 점들 |
| LINELIST | 선분 (2개씩) |
| LINESTRIP | 연결된 선 |
| TRIANGLELIST | 삼각형 (3개씩) ⭐가장 일반적 |
| TRIANGLESTRIP | 연결된 삼각형 |

### 2.5 Input Layout

정점 버퍼의 데이터 형식을 쉐이더에 알려줌:

```cpp
D3D11_INPUT_ELEMENT_DESC layout[] = {
    // SemanticName, Index, Format, Slot, Offset, InputClass, InstanceStep
    { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
};
```

---

## 3. Vertex Shader (VS)

### 3.1 역할

각 정점에 대해 실행되는 프로그램. **필수 단계**.

주요 작업:
- 좌표 변환 (Local → World → View → Clip)
- 조명 계산 (per-vertex)
- 텍스처 좌표 변환

### 3.2 기본 버텍스 쉐이더

```hlsl
// 입력 구조체
struct VS_INPUT {
    float3 position : POSITION;
    float3 normal : NORMAL;
    float2 texCoord : TEXCOORD0;
};

// 출력 구조체 (Pixel Shader로 전달)
struct VS_OUTPUT {
    float4 position : SV_POSITION;  // 필수! 클립 공간 위치
    float3 normal : NORMAL;
    float2 texCoord : TEXCOORD0;
};

// 상수 버퍼 (CPU에서 전달받는 데이터)
cbuffer ConstantBuffer : register(b0) {
    matrix World;
    matrix View;
    matrix Projection;
};

// 버텍스 쉐이더 메인 함수
VS_OUTPUT main(VS_INPUT input) {
    VS_OUTPUT output;
    
    // 좌표 변환
    float4 worldPos = mul(float4(input.position, 1.0f), World);
    float4 viewPos = mul(worldPos, View);
    output.position = mul(viewPos, Projection);
    
    // 법선 변환 (월드 공간으로)
    output.normal = mul(input.normal, (float3x3)World);
    
    // 텍스처 좌표 전달
    output.texCoord = input.texCoord;
    
    return output;
}
```

### 3.3 시맨틱 (Semantic)

데이터의 의미를 나타내는 이름:

| 시맨틱 | 의미 |
|--------|------|
| POSITION | 정점 위치 |
| NORMAL | 법선 벡터 |
| TEXCOORD | 텍스처 좌표 |
| COLOR | 정점 색상 |
| SV_POSITION | 시스템 값: 클립 공간 위치 (필수 출력) |

---

## 4. Tessellation (선택적)

### 4.1 개요

정점을 더 세분화하여 부드러운 곡면 생성.
DX11에서 추가된 기능.

```
Hull Shader → Tessellator → Domain Shader
     │              │              │
     ▼              ▼              ▼
  제어점 설정    세분화 수행    새 정점 계산
```

### 4.2 사용 사례

- 지형 LOD (Level of Detail)
- 캐릭터 피부
- 디스플레이스먼트 매핑

---

## 5. Geometry Shader (GS) - 선택적

### 5.1 역할

프리미티브(삼각형) 단위로 처리.
프리미티브를 생성, 수정, 삭제할 수 있음.

### 5.2 사용 사례

- 파티클 시스템 (점 → 쿼드)
- 실루엣 검출
- 그림자 볼륨 생성

```hlsl
[maxvertexcount(3)]
void main(triangle VS_OUTPUT input[3], 
          inout TriangleStream<GS_OUTPUT> stream) {
    // 삼각형의 3개 정점을 받아 처리
}
```

---

## 6. Rasterizer (RS)

### 6.1 역할

3D 기하를 2D 화면의 픽셀로 변환 (래스터화).
**고정 기능 단계**.

```
클립 공간의 삼각형        화면의 픽셀들
      △                   ████
     ╱ ╲                  ██████
    ╱   ╲        →       ████████
   ╱     ╲               ██████████
  ▔▔▔▔▔▔▔▔               ████████████
```

### 6.2 수행 작업

1. **클리핑**: 화면 밖 영역 제거
2. **원근 나눗셈**: w로 나눠서 NDC로
3. **뷰포트 변환**: NDC → 화면 좌표
4. **컬링**: 뒷면 제거 (선택)
5. **래스터화**: 픽셀 결정
6. **보간**: 정점 사이 값 보간

### 6.3 Rasterizer State

```cpp
D3D11_RASTERIZER_DESC rsDesc = {};
rsDesc.FillMode = D3D11_FILL_SOLID;     // SOLID 또는 WIREFRAME
rsDesc.CullMode = D3D11_CULL_BACK;      // 뒷면 컬링
rsDesc.FrontCounterClockwise = FALSE;   // 시계방향이 앞면
rsDesc.DepthClipEnable = TRUE;

device->CreateRasterizerState(&rsDesc, &rasterizerState);
context->RSSetState(rasterizerState);
```

| CullMode | 설명 |
|----------|------|
| CULL_NONE | 컬링 안 함 (양면 렌더링) |
| CULL_FRONT | 앞면 컬링 |
| CULL_BACK | 뒷면 컬링 ⭐일반적 |

---

## 7. Pixel Shader (PS)

### 7.1 역할

각 픽셀의 최종 색상을 계산. **필수 단계**.

### 7.2 기본 픽셀 쉐이더

```hlsl
// Vertex Shader에서 받은 데이터 (보간됨)
struct PS_INPUT {
    float4 position : SV_POSITION;
    float3 normal : NORMAL;
    float2 texCoord : TEXCOORD0;
};

// 텍스처와 샘플러
Texture2D diffuseTexture : register(t0);
SamplerState linearSampler : register(s0);

// 픽셀 쉐이더 메인 함수
float4 main(PS_INPUT input) : SV_TARGET {
    // 텍스처 샘플링
    float4 texColor = diffuseTexture.Sample(linearSampler, input.texCoord);
    
    // 간단한 조명 (디퓨즈)
    float3 lightDir = normalize(float3(1.0f, 1.0f, -1.0f));
    float NdotL = max(dot(input.normal, lightDir), 0.0f);
    
    // 최종 색상
    float4 finalColor = texColor * NdotL;
    finalColor.a = 1.0f;
    
    return finalColor;  // SV_TARGET = 렌더 타겟에 출력
}
```

### 7.3 텍스처 샘플링

```hlsl
// 텍스처 선언
Texture2D myTexture : register(t0);   // 텍스처 슬롯 0
Texture2D normalMap : register(t1);   // 텍스처 슬롯 1

// 샘플러 선언
SamplerState samplerLinear : register(s0);
SamplerState samplerPoint : register(s1);

// 샘플링
float4 color = myTexture.Sample(samplerLinear, texCoord);
```

---

## 8. Output Merger (OM)

### 8.1 역할

최종 픽셀을 렌더 타겟에 기록.
깊이 테스트, 스텐실 테스트, 블렌딩 수행.

### 8.2 깊이 테스트 (Depth Test)

가까운 물체가 먼 물체를 가림:

```cpp
D3D11_DEPTH_STENCIL_DESC dsDesc = {};
dsDesc.DepthEnable = TRUE;
dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
dsDesc.DepthFunc = D3D11_COMPARISON_LESS;  // 더 가까우면 통과

device->CreateDepthStencilState(&dsDesc, &depthStencilState);
context->OMSetDepthStencilState(depthStencilState, 0);
```

### 8.3 블렌딩 (Blending)

투명 오브젝트 렌더링:

```
최종 색상 = (소스 색상 × 소스 블렌드) ○ (대상 색상 × 대상 블렌드)
```

```cpp
D3D11_BLEND_DESC blendDesc = {};
blendDesc.RenderTarget[0].BlendEnable = TRUE;
blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
// ... 알파 블렌딩 설정
```

---

## 9. 상수 버퍼 (Constant Buffer)

### 9.1 역할

CPU에서 쉐이더로 데이터 전달.
프레임마다, 오브젝트마다 변하는 값들.

### 9.2 C++ 구조체

```cpp
// 16바이트 정렬 필수!
struct alignas(16) ConstantBuffer {
    XMMATRIX world;
    XMMATRIX view;
    XMMATRIX projection;
};
```

### 9.3 HLSL 상수 버퍼

```hlsl
cbuffer PerFrame : register(b0) {
    matrix View;
    matrix Projection;
    float3 CameraPosition;
    float Time;
};

cbuffer PerObject : register(b1) {
    matrix World;
    float4 MaterialColor;
};
```

### 9.4 패킹 규칙

HLSL은 16바이트(float4) 경계로 패킹:

```hlsl
cbuffer Example : register(b0) {
    float a;     // 4바이트
    float3 b;    // 12바이트 → a와 b가 같은 16바이트에
    float4 c;    // 16바이트 (새 줄)
    float d;     // 4바이트
    float e;     // 4바이트
    // 8바이트 패딩이 추가됨
};
```

---

## 10. 리소스 바인딩

### 10.1 슬롯 기반 바인딩

```cpp
// 상수 버퍼 (b0, b1, ...)
context->VSSetConstantBuffers(0, 1, &constantBuffer);

// 텍스처 (t0, t1, ...)
context->PSSetShaderResources(0, 1, &textureView);

// 샘플러 (s0, s1, ...)
context->PSSetSamplers(0, 1, &samplerState);

// 버텍스 버퍼
UINT stride = sizeof(Vertex);
UINT offset = 0;
context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
```

### 10.2 전체 렌더링 흐름

```cpp
// 1. Input Assembler 설정
context->IASetInputLayout(inputLayout);
context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
context->IASetIndexBuffer(ib, DXGI_FORMAT_R32_UINT, 0);
context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

// 2. 쉐이더 설정
context->VSSetShader(vertexShader, nullptr, 0);
context->PSSetShader(pixelShader, nullptr, 0);

// 3. 상수 버퍼 설정
context->VSSetConstantBuffers(0, 1, &constantBuffer);
context->PSSetConstantBuffers(0, 1, &constantBuffer);

// 4. 텍스처 설정
context->PSSetShaderResources(0, 1, &textureView);
context->PSSetSamplers(0, 1, &samplerState);

// 5. 래스터라이저 설정
context->RSSetState(rasterizerState);
context->RSSetViewports(1, &viewport);

// 6. Output Merger 설정
context->OMSetRenderTargets(1, &renderTargetView, depthStencilView);
context->OMSetDepthStencilState(depthStencilState, 0);
context->OMSetBlendState(blendState, nullptr, 0xFFFFFFFF);

// 7. 그리기!
context->DrawIndexed(indexCount, 0, 0);
```

---

## ✅ 체크리스트

- [ ] 파이프라인 각 단계의 역할 설명 가능
- [ ] IA, VS, RS, PS, OM 순서와 역할 이해
- [ ] Vertex Shader가 하는 일 이해
- [ ] Pixel Shader가 하는 일 이해
- [ ] 상수 버퍼의 용도와 패킹 규칙 이해
- [ ] 깊이 테스트와 블렌딩 개념 이해
- [ ] 시맨틱의 역할 이해

---

## 🔗 다음 문서

1단계 학습 문서로 돌아가서 실습을 시작하세요:
[1단계: 런타임 골격](../../phase-01-runtime/README.md)
