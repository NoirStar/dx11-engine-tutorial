// ============================================================================
// VertexShader.hlsl
// 기본 버텍스 셰이더
// ============================================================================
// 
// 📖 학습 포인트:
//   - HLSL 문법 기초
//   - 시맨틱(Semantic) 이해
//   - 상수 버퍼(Constant Buffer)
//   - 공간 변환 (Model → World → View → Projection)
// 
// ============================================================================

// ============================================================================
// 상수 버퍼
// ============================================================================
// 힌트: 상수 버퍼는 16바이트 정렬이 필요함
// 힌트: 매 프레임마다 업데이트되는 데이터
//
// cbuffer PerFrameBuffer : register(b0)
// {
//     matrix ViewMatrix;
//     matrix ProjectionMatrix;
// };
// 
// cbuffer PerObjectBuffer : register(b1)
// {
//     matrix WorldMatrix;
// };

// ============================================================================
// 입력 구조체
// ============================================================================
// 힌트: C++ 측 Vertex 구조체와 1:1 매칭 필요
// 힌트: 시맨틱은 Input Layout에서 사용됨
//
struct VS_INPUT
{
    float3 Position : POSITION;   // 로컬 좌표
    // TODO: 추가 속성
    // float3 Normal   : NORMAL;     // 노멀 벡터
    // float2 TexCoord : TEXCOORD0;  // 텍스처 좌표
    // float4 Color    : COLOR0;     // 버텍스 컬러
};

// ============================================================================
// 출력 구조체
// ============================================================================
// 힌트: 래스터라이저를 거쳐 픽셀 셰이더로 보간됨
// 힌트: SV_POSITION은 시스템 값(필수)
//
struct VS_OUTPUT
{
    float4 Position : SV_POSITION;  // 클립 공간 좌표 (필수)
    // TODO: 픽셀 셰이더로 전달할 데이터
    // float3 WorldPos : TEXCOORD0;    // 월드 좌표
    // float3 Normal   : TEXCOORD1;    // 월드 노멀
    // float2 TexCoord : TEXCOORD2;    // 텍스처 좌표
    // float4 Color    : COLOR0;       // 버텍스 컬러
};

// ============================================================================
// 메인 함수
// ============================================================================
VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    
    // TODO: 공간 변환 구현
    // 
    // 힌트 1: 로컬 → 월드 변환
    // float4 worldPos = mul(float4(input.Position, 1.0f), WorldMatrix);
    // 
    // 힌트 2: 월드 → 뷰 변환
    // float4 viewPos = mul(worldPos, ViewMatrix);
    // 
    // 힌트 3: 뷰 → 클립 변환
    // float4 clipPos = mul(viewPos, ProjectionMatrix);
    // 
    // 힌트 4: 또는 한 번에
    // matrix MVP = mul(mul(WorldMatrix, ViewMatrix), ProjectionMatrix);
    // output.Position = mul(float4(input.Position, 1.0f), MVP);
    
    // 간단한 패스스루 (변환 없음)
    output.Position = float4(input.Position, 1.0f);
    
    // TODO: 노멀 변환 (비균등 스케일 고려)
    // 힌트: 노멀은 역전치 행렬로 변환해야 함
    // float3x3 normalMatrix = (float3x3)transpose(inverse(WorldMatrix));
    // output.Normal = normalize(mul(input.Normal, normalMatrix));
    
    return output;
}
