# RenderDoc 사용법

## 📋 개요

RenderDoc은 무료 오픈소스 그래픽스 디버거입니다.
GPU에서 실행되는 렌더링 작업을 캡처하고 분석할 수 있습니다.

---

## 1. RenderDoc 소개

### 1.1 왜 RenderDoc이 필요한가?

1. **렌더링 버그 디버깅**: 화면이 검은색? 텍스처가 안 보여? 원인 추적
2. **Draw Call 분석**: 각 드로우 콜에서 무슨 일이 일어나는지 확인
3. **쉐이더 디버깅**: 쉐이더 코드 스텝 실행
4. **리소스 검사**: 텍스처, 버퍼 내용 직접 확인
5. **성능 분석**: 파이프라인 병목 확인

### 1.2 지원 API

- ✅ DirectX 11
- ✅ DirectX 12
- ✅ OpenGL
- ✅ Vulkan
- ❌ DirectX 9 (제한적)

---

## 2. 설치

### 2.1 다운로드

1. [RenderDoc 공식 사이트](https://renderdoc.org/) 방문
2. "Download" 페이지에서 최신 버전 다운로드
3. 설치 프로그램 실행

### 2.2 설치 옵션

```
☑️ Install RenderDoc
☑️ Associate .rdc files  (캡처 파일 연결)
☑️ Add to PATH          (명령줄 사용시)
```

---

## 3. 기본 사용법

### 3.1 애플리케이션 실행

1. RenderDoc 실행
2. "File" → "Launch Application" (또는 단축키 `Ctrl+L`)
3. "Executable Path": 디버깅할 exe 파일 선택
4. "Working Directory": 실행 디렉터리 설정
5. "Launch" 클릭

### 3.2 프레임 캡처

애플리케이션이 실행되면:

1. **F12** 또는 **Print Screen**: 현재 프레임 캡처
2. 또는 RenderDoc 오버레이의 캡처 버튼 클릭

### 3.3 Visual Studio 통합

Visual Studio에서 직접 실행:

1. Visual Studio 확장 설치: "확장" → "확장 관리" → "RenderDoc" 검색
2. 설치 후 "확장" → "RenderDoc" → "Capture Frame"
3. 또는 프로젝트 우클릭 → "Launch with RenderDoc"

---

## 4. 캡처 분석하기

### 4.1 캡처 파일 열기

캡처 후 RenderDoc에 `.rdc` 파일이 표시됩니다. 더블클릭하여 열기.

### 4.2 메인 화면 구성

```
┌───────────────────────────────────────────────────────────┐
│  Event Browser    │  API Inspector                        │
│  ─────────────    │  ─────────────                        │
│  ▶ Frame Start    │  Draw: 47                             │
│    Clear          │  Vertices: 1536                       │
│    Draw(36)       │  Instances: 1                         │
│    Draw(1536)     │  Topology: Triangle List              │
│    ...            │                                       │
├───────────────────┼───────────────────────────────────────│
│  Texture Viewer   │  Pipeline State                       │
│  ─────────────    │  ─────────────                        │
│  [텍스처 미리보기]│  IA │ VS │ HS │ DS │ GS │ RS │ PS │ OM│
│                   │  Input Assembler                      │
│                   │    Vertex Buffers: 1                  │
│                   │    Index Buffer: Yes                  │
└───────────────────┴───────────────────────────────────────┘
```

### 4.3 Event Browser

모든 Draw Call과 API 호출을 시간순으로 표시:

- **▶ 아이콘**: 확장 가능한 그룹
- **각 이벤트 클릭**: 해당 시점의 상태 확인
- **색상 코딩**: 드로우 콜, 상태 변경 등 구분

### 4.4 Pipeline State

현재 선택된 이벤트의 파이프라인 상태:

```
IA (Input Assembler)
├── 정점 버퍼
├── 인덱스 버퍼
└── Input Layout

VS (Vertex Shader)
├── 쉐이더 코드
├── 상수 버퍼
└── 입력/출력 시그니처

PS (Pixel Shader)
├── 쉐이더 코드
├── 텍스처
├── 샘플러
└── 상수 버퍼

OM (Output Merger)
├── 렌더 타겟
├── 깊이 스텐실
└── 블렌드 상태
```

---

## 5. 실용적인 디버깅 시나리오

### 5.1 "화면이 검은색이에요"

**체크 리스트**:

1. **Event Browser 확인**: Draw 이벤트가 있는지?
2. **Clear 확인**: ClearRenderTargetView가 호출되었는지?
3. **Texture Viewer**: 렌더 타겟에 뭐가 그려졌는지?
4. **Pipeline State > OM**: 올바른 렌더 타겟이 바인딩되었는지?
5. **Viewport**: 뷰포트가 제대로 설정되었는지?

### 5.2 "메시가 안 보여요"

**체크 리스트**:

1. **Pipeline State > IA**: 정점 버퍼 바인딩 확인
2. **VS Input**: 정점 데이터가 올바른지?
3. **VS Output**: 변환된 위치가 화면 안인지?
4. **Rasterizer State**: Cull mode 확인 (뒷면 컬링?)
5. **Depth Test**: 깊이 테스트에서 걸러지는지?

### 5.3 "텍스처가 안 나와요"

**체크 리스트**:

1. **Pipeline State > PS**: 텍스처 바인딩 확인
2. **Resource Inspector**: 텍스처 내용 직접 확인
3. **Sampler**: 샘플러 설정 확인 (UV 범위 등)
4. **UV 좌표**: VS 출력에서 UV 값 확인

---

## 6. 텍스처 뷰어

### 6.1 기능

- **채널 선택**: R, G, B, A 개별 표시
- **밉맵 레벨**: 각 밉 레벨 확인
- **배열 슬라이스**: 텍스처 배열 탐색
- **히스토그램**: 값 분포 확인
- **Range**: 표시 범위 조절 (HDR 텍스처용)

### 6.2 유용한 단축키

| 단축키 | 기능 |
|--------|------|
| R, G, B, A | 채널 토글 |
| Ctrl+H | 하이라이트 표시 |
| 마우스 휠 | 줌 |
| 중간 버튼 드래그 | 팬 |

---

## 7. 메시 뷰어

### 7.1 기능

정점 데이터를 3D로 시각화:

1. **Pipeline State > IA > Mesh View** 클릭
2. 또는 이벤트 우클릭 → "Open Mesh Viewer"

### 7.2 표시 옵션

- **Solid**: 솔리드 렌더링
- **Wireframe**: 와이어프레임
- **VS Input**: 변환 전 정점
- **VS Output**: 변환 후 정점

---

## 8. 쉐이더 디버깅

### 8.1 쉐이더 코드 보기

1. **Pipeline State > VS 또는 PS** 선택
2. "View Shader" 클릭
3. HLSL 소스 (심볼 있으면) 또는 디스어셈블리 표시

### 8.2 쉐이더 디버깅

1. **Texture Viewer**에서 픽셀 우클릭
2. "Debug This Pixel" 선택
3. 스텝 실행, 변수 확인 가능

---

## 9. 성능 분석

### 9.1 타이밍 정보

1. "Window" → "Performance Counter Viewer"
2. 각 Draw Call의 GPU 시간 확인

### 9.2 통계

- Draw Call 수
- 정점/삼각형 수
- 상태 변경 횟수

---

## 10. 팁과 트릭

### 10.1 캡처 최적화

```cpp
// 디버그 빌드에서 캡처하면 더 많은 정보 얻음
#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
```

### 10.2 마커 추가 (코드에서)

```cpp
// ID3DUserDefinedAnnotation 사용
ComPtr<ID3DUserDefinedAnnotation> annotation;
context->QueryInterface(IID_PPV_ARGS(&annotation));

annotation->BeginEvent(L"Render Scene");
// 렌더링 코드...
annotation->EndEvent();
```

### 10.3 자주 쓰는 단축키

| 단축키 | 기능 |
|--------|------|
| F12 | 프레임 캡처 |
| Ctrl+L | 앱 실행 |
| Tab | 이벤트 간 이동 |
| Ctrl+F | 이벤트 검색 |
| Ctrl+G | 이벤트 번호로 이동 |

---

## ✅ 체크리스트

- [ ] RenderDoc 설치 완료
- [ ] 테스트 앱 캡처 성공
- [ ] Event Browser 사용법 이해
- [ ] Pipeline State 읽는 법 이해
- [ ] Texture Viewer 사용법 이해
- [ ] 기본적인 디버깅 시나리오 숙지

---

## 🔗 다음 단계

환경 설정이 모두 완료되었습니다!
[1단계: 런타임 골격](../phase-01-runtime/README.md)으로 진행하세요.
