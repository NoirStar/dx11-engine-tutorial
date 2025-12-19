# 그래픽스 수학 기초

## 📋 개요

3D 그래픽스를 위한 필수 수학 개념을 배웁니다.
벡터, 행렬, 변환을 이해하면 엔진 개발이 훨씬 수월해집니다.

---

## 1. 벡터 (Vector)

### 1.1 벡터란?

벡터는 **크기와 방향**을 가진 양입니다.

```
      ↗ (3, 2)
     /
    /
   /
  ●───────→ x
  │
  │
  ↓ y
```

게임에서 벡터의 용도:
- **위치**: 물체가 어디에 있는가
- **방향**: 어디를 향하고 있는가
- **속도**: 어느 방향으로 얼마나 빠르게

### 1.2 벡터 표현

```cpp
// 2D 벡터
struct Vector2 {
    float x, y;
};

// 3D 벡터
struct Vector3 {
    float x, y, z;
};

// 4D 벡터 (동차 좌표)
struct Vector4 {
    float x, y, z, w;
};
```

### 1.3 벡터 연산

```cpp
// 덧셈
Vector3 add(Vector3 a, Vector3 b) {
    return { a.x + b.x, a.y + b.y, a.z + b.z };
}

// 뺄셈
Vector3 subtract(Vector3 a, Vector3 b) {
    return { a.x - b.x, a.y - b.y, a.z - b.z };
}

// 스칼라 곱
Vector3 scale(Vector3 v, float s) {
    return { v.x * s, v.y * s, v.z * s };
}
```

### 1.4 벡터 크기 (Magnitude)

```cpp
// |v| = √(x² + y² + z²)
float length(Vector3 v) {
    return std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}

// 제곱 크기 (sqrt 없이 비교할 때 유용)
float lengthSquared(Vector3 v) {
    return v.x*v.x + v.y*v.y + v.z*v.z;
}
```

### 1.5 정규화 (Normalize)

크기가 1인 **단위 벡터**로 만들기:

```cpp
Vector3 normalize(Vector3 v) {
    float len = length(v);
    if (len > 0) {
        return { v.x/len, v.y/len, v.z/len };
    }
    return { 0, 0, 0 };
}
```

**용도**: 방향만 필요할 때 (조명 계산, 이동 방향 등)

### 1.6 내적 (Dot Product)

```cpp
// a · b = ax*bx + ay*by + az*bz
float dot(Vector3 a, Vector3 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}
```

**의미**: `a · b = |a| * |b| * cos(θ)`

| 결과 | 의미 |
|------|------|
| > 0 | 같은 방향 (예각) |
| = 0 | 수직 (90°) |
| < 0 | 반대 방향 (둔각) |

**용도**:
- 두 벡터 사이 각도 계산
- 물체가 앞에 있는지 뒤에 있는지
- 조명 계산 (빛과 표면의 각도)

### 1.7 외적 (Cross Product)

```cpp
// a × b = 두 벡터에 수직인 벡터
Vector3 cross(Vector3 a, Vector3 b) {
    return {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}
```

```
        결과 벡터
           ↑
           │
           │
    a ─────┼───── b
           │
```

**용도**:
- 표면의 법선(normal) 벡터 계산
- 두 벡터가 이루는 평면에 수직인 방향

---

## 2. 행렬 (Matrix)

### 2.1 행렬이란?

행렬은 숫자를 사각형으로 배열한 것입니다.
**변환(이동, 회전, 크기)을 표현**합니다.

```
     열 0   열 1   열 2   열 3
    ┌────────────────────────┐
행0 │ m00   m01   m02   m03  │
행1 │ m10   m11   m12   m13  │
행2 │ m20   m21   m22   m23  │
행3 │ m30   m31   m32   m33  │
    └────────────────────────┘
          4×4 행렬
```

### 2.2 행렬 표현

```cpp
struct Matrix4x4 {
    float m[4][4];  // m[행][열]
    
    // 또는 1D 배열
    // float m[16];
};
```

### 2.3 행렬 곱셈

```
C = A × B

C[i][j] = Σ A[i][k] × B[k][j]
```

```cpp
Matrix4x4 multiply(const Matrix4x4& A, const Matrix4x4& B) {
    Matrix4x4 result = {};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++) {
                result.m[i][j] += A.m[i][k] * B.m[k][j];
            }
        }
    }
    return result;
}
```

**중요**: `A × B ≠ B × A` (교환법칙 성립 안 함!)

### 2.4 단위 행렬 (Identity Matrix)

```
    ┌─────────────────┐
    │ 1   0   0   0   │
I = │ 0   1   0   0   │
    │ 0   0   1   0   │
    │ 0   0   0   1   │
    └─────────────────┘

A × I = A
I × A = A
```

---

## 3. 변환 행렬 (Transformation)

### 3.1 이동 (Translation)

```
         ┌─────────────────┐
         │ 1   0   0   tx  │
    T  = │ 0   1   0   ty  │
         │ 0   0   1   tz  │
         │ 0   0   0   1   │
         └─────────────────┘
```

(x, y, z) → (x + tx, y + ty, z + tz)

### 3.2 크기 (Scale)

```
         ┌─────────────────┐
         │ sx  0   0   0   │
    S  = │ 0   sy  0   0   │
         │ 0   0   sz  0   │
         │ 0   0   0   1   │
         └─────────────────┘
```

(x, y, z) → (x * sx, y * sy, z * sz)

### 3.3 회전 (Rotation)

**X축 회전**:
```
         ┌────────────────────────┐
         │ 1    0       0      0  │
   Rx  = │ 0   cos(θ) -sin(θ)  0  │
         │ 0   sin(θ)  cos(θ)  0  │
         │ 0    0       0      1  │
         └────────────────────────┘
```

**Y축 회전**:
```
         ┌────────────────────────┐
         │ cos(θ)  0   sin(θ)  0  │
   Ry  = │   0     1     0     0  │
         │-sin(θ)  0   cos(θ)  0  │
         │   0     0     0     1  │
         └────────────────────────┘
```

**Z축 회전**:
```
         ┌────────────────────────┐
         │ cos(θ) -sin(θ)  0   0  │
   Rz  = │ sin(θ)  cos(θ)  0   0  │
         │   0       0     1   0  │
         │   0       0     0   1  │
         └────────────────────────┘
```

### 3.4 변환 합성

여러 변환을 하나로 합치기:

```
최종 = 이동 × 회전 × 크기
    = T × R × S
```

**순서 중요!** 보통 S → R → T 순으로 적용 (오른쪽부터 왼쪽으로)

```cpp
Matrix4x4 worldMatrix = Translation * Rotation * Scale;
Vector4 worldPos = worldMatrix * localPos;
```

---

## 4. 좌표계와 공간

### 4.1 좌표계 종류

```
왼손 좌표계 (DirectX)      오른손 좌표계 (OpenGL)
    y                          y
    ↑                          ↑
    │                          │
    │                          │
    └────→ x                   └────→ x
   /                          /
  ↙                          ↙
 z (화면 안으로)             z (화면 밖으로)
```

DirectX는 **왼손 좌표계**를 사용합니다.

### 4.2 공간 변환 파이프라인

```
로컬 공간 (Local/Object Space)
    │
    │ World Matrix
    ▼
월드 공간 (World Space)
    │
    │ View Matrix
    ▼
뷰 공간 (View/Camera Space)
    │
    │ Projection Matrix
    ▼
클립 공간 (Clip Space)
    │
    │ ÷ w (Perspective Division)
    ▼
NDC (Normalized Device Coordinates)
    │
    │ Viewport Transform
    ▼
화면 공간 (Screen Space)
```

### 4.3 각 공간의 의미

| 공간 | 설명 |
|------|------|
| Local | 모델 자체의 좌표 (중심이 원점) |
| World | 게임 세계에서의 위치 |
| View | 카메라 기준 좌표 (카메라가 원점) |
| Clip | 절두체 내부인지 판단용 |
| NDC | x, y, z 모두 [-1, 1] 범위 |
| Screen | 픽셀 좌표 |

---

## 5. 뷰 행렬 (View Matrix)

### 5.1 카메라 정의

```cpp
struct Camera {
    Vector3 position;  // 카메라 위치
    Vector3 target;    // 바라보는 지점
    Vector3 up;        // 위쪽 방향 (보통 0, 1, 0)
};
```

### 5.2 LookAt 행렬 계산

```cpp
Matrix4x4 lookAt(Vector3 eye, Vector3 target, Vector3 up) {
    // 카메라가 바라보는 방향 (앞)
    Vector3 zAxis = normalize(target - eye);  // 또는 eye - target (DirectX)
    
    // 카메라의 오른쪽
    Vector3 xAxis = normalize(cross(up, zAxis));
    
    // 카메라의 위쪽
    Vector3 yAxis = cross(zAxis, xAxis);
    
    // 뷰 행렬 구성
    // ...
}
```

DirectX에서는 `XMMatrixLookAtLH` 사용.

---

## 6. 투영 행렬 (Projection Matrix)

### 6.1 원근 투영 (Perspective)

멀리 있는 물체가 작게 보이는 자연스러운 투영.

```cpp
// fovY: 수직 시야각 (라디안)
// aspect: 가로/세로 비율
// nearZ: 근평면
// farZ: 원평면
Matrix4x4 perspectiveFov(float fovY, float aspect, float nearZ, float farZ);
```

DirectX: `XMMatrixPerspectiveFovLH`

```
        Far Plane
      ┌───────────┐
     /│           │\
    / │           │ \
   /  │           │  \
  /   │           │   \
 /    │           │    \
◉─────┼───────────┼─────  View Frustum (절두체)
 \    │ Near Plane│    /
  \   │           │   /
   \  │           │  /
    \ │           │ /
     \│           │/
      └───────────┘
     Camera
```

### 6.2 직교 투영 (Orthographic)

거리에 관계없이 같은 크기. UI, 2D 게임, 에디터에서 사용.

```cpp
Matrix4x4 orthographic(float width, float height, float nearZ, float farZ);
```

DirectX: `XMMatrixOrthographicLH`

---

## 7. DirectXMath 라이브러리

### 7.1 기본 타입

```cpp
#include <DirectXMath.h>
using namespace DirectX;

XMFLOAT2  // 2D 벡터 저장용
XMFLOAT3  // 3D 벡터 저장용
XMFLOAT4  // 4D 벡터 저장용
XMFLOAT4X4  // 4x4 행렬 저장용

XMVECTOR  // SIMD 연산용 벡터 (레지스터)
XMMATRIX  // SIMD 연산용 행렬 (레지스터)
```

### 7.2 로드/스토어 패턴

```cpp
// 메모리 → 레지스터 (연산용)
XMFLOAT3 posStorage = { 1.0f, 2.0f, 3.0f };
XMVECTOR pos = XMLoadFloat3(&posStorage);

// 연산
XMVECTOR scaled = XMVectorScale(pos, 2.0f);

// 레지스터 → 메모리 (저장용)
XMFLOAT3 result;
XMStoreFloat3(&result, scaled);
```

### 7.3 자주 쓰는 함수

```cpp
// 벡터 연산
XMVectorAdd(v1, v2);
XMVectorSubtract(v1, v2);
XMVectorScale(v, scalar);
XMVector3Length(v);
XMVector3Normalize(v);
XMVector3Dot(v1, v2);
XMVector3Cross(v1, v2);

// 행렬 생성
XMMatrixIdentity();
XMMatrixTranslation(x, y, z);
XMMatrixScaling(sx, sy, sz);
XMMatrixRotationX(angle);
XMMatrixRotationY(angle);
XMMatrixRotationZ(angle);

// 카메라/투영
XMMatrixLookAtLH(eye, focus, up);
XMMatrixPerspectiveFovLH(fov, aspect, nearZ, farZ);

// 행렬 연산
XMMatrixMultiply(A, B);
XMMatrixTranspose(M);
XMMatrixInverse(nullptr, M);

// 벡터 × 행렬
XMVector3Transform(v, M);       // w=1 (위치)
XMVector3TransformNormal(v, M); // w=0 (방향)
```

### 7.4 예제: 월드 행렬 만들기

```cpp
// 위치: (10, 0, 5)
// Y축 45도 회전
// 크기: 2배

XMMATRIX scale = XMMatrixScaling(2.0f, 2.0f, 2.0f);
XMMATRIX rotation = XMMatrixRotationY(XM_PIDIV4);  // 45도 = π/4
XMMATRIX translation = XMMatrixTranslation(10.0f, 0.0f, 5.0f);

// 순서: Scale → Rotate → Translate
XMMATRIX world = scale * rotation * translation;

// 저장
XMFLOAT4X4 worldMatrix;
XMStoreFloat4x4(&worldMatrix, world);
```

---

## 8. 각도 단위

### 8.1 도(Degree) vs 라디안(Radian)

```
180도 = π 라디안
1도 = π/180 라디안
1라디안 = 180/π 도
```

```cpp
// 변환
float degToRad(float degrees) {
    return degrees * (XM_PI / 180.0f);
}

float radToDeg(float radians) {
    return radians * (180.0f / XM_PI);
}

// DirectXMath 제공
XMConvertToRadians(45.0f);  // 45도 → 라디안
XMConvertToDegrees(XM_PIDIV4);  // π/4 → 45도
```

### 8.2 상수

```cpp
XM_PI        // π
XM_2PI       // 2π (360도)
XM_PIDIV2    // π/2 (90도)
XM_PIDIV4    // π/4 (45도)
```

---

## ✅ 체크리스트

- [ ] 벡터 내적의 기하학적 의미 설명 가능
- [ ] 벡터 외적의 용도 이해
- [ ] 변환 행렬 합성 순서 이해 (S × R × T)
- [ ] Local → World → View → Clip 파이프라인 이해
- [ ] 원근 투영 vs 직교 투영 차이 이해
- [ ] DirectXMath 로드/스토어 패턴 이해
- [ ] 왼손/오른손 좌표계 차이 이해

---

## 🔗 다음 문서

[그래픽스 파이프라인 이해](02-graphics-pipeline.md)로 이동하세요.
