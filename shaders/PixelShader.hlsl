// ============================================================================
// PixelShader.hlsl
// 기본 픽셀 셰이더
// ============================================================================
// 
// 📖 학습 포인트:
//   - 픽셀 셰이더 기초
//   - 텍스처 샘플링
//   - 라이팅 기본 개념
//   - 시스템 값 시맨틱 (SV_TARGET)
// 
// ============================================================================

// ============================================================================
// 텍스처 및 샘플러
// ============================================================================
// 힌트: t레지스터 = 텍스처, s레지스터 = 샘플러
//
// Texture2D DiffuseTexture : register(t0);
// SamplerState LinearSampler : register(s0);

// ============================================================================
// 상수 버퍼
// ============================================================================
// 힌트: 머티리얼 속성, 라이트 정보 등
//
// cbuffer MaterialBuffer : register(b2)
// {
//     float4 DiffuseColor;
//     float4 AmbientColor;
//     float Shininess;
//     float3 padding;
// };
// 
// cbuffer LightBuffer : register(b3)
// {
//     float3 LightDirection;
//     float padding1;
//     float3 LightColor;
//     float padding2;
// };

// ============================================================================
// 입력 구조체
// ============================================================================
// 힌트: 버텍스 셰이더의 출력과 동일해야 함
//
struct PS_INPUT
{
    float4 Position : SV_POSITION;  // 래스터화된 화면 좌표
    // TODO: 버텍스 셰이더에서 받은 데이터
    // float3 WorldPos : TEXCOORD0;
    // float3 Normal   : TEXCOORD1;
    // float2 TexCoord : TEXCOORD2;
    // float4 Color    : COLOR0;
};

// ============================================================================
// 메인 함수
// ============================================================================
// 힌트: 반환 타입과 SV_TARGET 시맨틱
// 힌트: SV_TARGET0은 첫 번째 렌더 타겟
//
float4 main(PS_INPUT input) : SV_TARGET
{
    // TODO: 최종 색상 계산
    
    // 방법 1: 단색 출력
    float4 finalColor = float4(0.4f, 0.6f, 0.9f, 1.0f);  // 하늘색
    
    // 방법 2: 버텍스 컬러 사용
    // float4 finalColor = input.Color;
    
    // 방법 3: 텍스처 샘플링
    // 힌트: Sample() 함수로 텍스처에서 색상 읽기
    // float4 texColor = DiffuseTexture.Sample(LinearSampler, input.TexCoord);
    // float4 finalColor = texColor * DiffuseColor;
    
    // 방법 4: 간단한 디퓨즈 라이팅 (Lambert)
    // 힌트: N·L 계산
    // float3 N = normalize(input.Normal);
    // float3 L = normalize(-LightDirection);  // 라이트 방향의 반대
    // float NdotL = max(dot(N, L), 0.0f);
    // 
    // float3 diffuse = DiffuseColor.rgb * LightColor * NdotL;
    // float3 ambient = AmbientColor.rgb;
    // float4 finalColor = float4(ambient + diffuse, 1.0f);
    
    // 방법 5: Blinn-Phong 스페큘러
    // 힌트: Half Vector 사용
    // float3 V = normalize(CameraPosition - input.WorldPos);
    // float3 H = normalize(L + V);
    // float NdotH = max(dot(N, H), 0.0f);
    // float specular = pow(NdotH, Shininess);
    
    return finalColor;
}

// ============================================================================
// 디버그용 셰이더 변형
// ============================================================================

// 노멀 시각화
// float4 DebugNormals(PS_INPUT input) : SV_TARGET
// {
//     float3 normal = normalize(input.Normal);
//     return float4(normal * 0.5f + 0.5f, 1.0f);  // [-1,1] → [0,1]
// }

// UV 시각화
// float4 DebugUVs(PS_INPUT input) : SV_TARGET
// {
//     return float4(input.TexCoord, 0.0f, 1.0f);
// }

// 깊이 시각화
// float4 DebugDepth(PS_INPUT input) : SV_TARGET
// {
//     float depth = input.Position.z;  // 정규화된 깊이
//     return float4(depth, depth, depth, 1.0f);
// }
