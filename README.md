# DX11 Engine Tutorial

## 📚 프로젝트 소개

DirectX 11 기반 게임 엔진/렌더러 개발 학습 프로젝트입니다.  
**엔진 개발자 취업**을 목표로 하는 분들을 위해 설계되었습니다.

> ⚠️ 이 프로젝트는 **학습용**입니다. 코드를 직접 작성하면서 개념을 익히도록 설계되었습니다.

---

## 🎯 학습 목표

- DirectX 11 그래픽스 파이프라인 완벽 이해
- 현대적인 C++ (C++17/20) 스타일의 엔진 코드 작성
- 게임 엔진 아키텍처 패턴 습득
- 취업 포트폴리오용 3D 데모 완성

---

## 📖 커리큘럼 개요

| 단계 | 주제 | 예상 소요 |
|------|------|-----------|
| 0 | [환경 설정](docs/phase-00-environment/README.md) | 1-2일 |
| 1 | [런타임 골격](docs/phase-01-runtime/README.md) | 3-5일 |
| 2 | [Renderer 추상화](docs/phase-02-renderer/README.md) | 3-4일 |
| 3 | [리소스 시스템](docs/phase-03-resources/README.md) | 5-7일 |
| 4 | [첫 출력 (삼각형/큐브)](docs/phase-04-first-render/README.md) | 3-5일 |
| 5 | [프레임 구조](docs/phase-05-frame-structure/README.md) | 3-4일 |
| 6 | [병렬화](docs/phase-06-multithreading/README.md) | 5-7일 |
| 7 | [씬 구성](docs/phase-07-scene/README.md) | 5-7일 |
| 8 | [최종 결과물](docs/phase-08-final/README.md) | 7-10일 |

**총 예상 소요: 5-8주**

---

## 🔧 개발 환경

- **OS**: Windows 10/11
- **IDE**: VS Code + CMake
- **컴파일러**: MSVC (Visual Studio Build Tools)
- **빌드 시스템**: CMake + Ninja
- **SDK**: Windows SDK 10.0.22621.0+
- **C++ Standard**: C++20
- **Graphics API**: DirectX 11
- **디버깅 도구**: RenderDoc, PIX

---

## 📁 프로젝트 구조

```
dx11-engine-tutorial/
├── docs/                      # 학습 가이드 문서
│   ├── phase-00-environment/  # 0단계: 환경 설정
│   ├── phase-01-runtime/      # 1단계: 런타임 골격
│   ├── ...
│   └── concepts/              # 공통 개념 문서
│       ├── cpp-modern/        # 현대 C++ 개념
│       ├── graphics/          # 그래픽스 이론
│       └── engine/            # 엔진 아키텍처
├── src/                       # 소스 코드 (TODO/힌트 포함)
│   ├── Core/                  # 코어 시스템
│   ├── Platform/              # 플랫폼 레이어
│   ├── Renderer/              # 렌더러
│   ├── Resources/             # 리소스 시스템
│   └── main.cpp               # 진입점
├── shaders/                   # HLSL 쉐이더
├── assets/                    # 리소스 (텍스처, 모델 등)
└── solutions/                 # 단계별 완성 코드 (참고용)
```

---

## 🚀 시작하기

1. [0단계 문서](docs/phase-00-environment/README.md)를 읽고 환경을 설정하세요.
2. 각 단계별 문서의 **개념 설명**을 먼저 읽으세요.
3. `src/` 폴더의 TODO를 따라 코드를 작성하세요.
4. 막히면 **힌트**를 참고하고, 그래도 안되면 `solutions/` 참고

---

## 📌 학습 철학

1. **이론 먼저**: 코드 전에 개념을 확실히 이해
2. **직접 작성**: 복붙 금지, TODO를 보고 직접 구현
3. **작게 시작**: 한 번에 하나씩, 점진적으로 확장
4. **디버깅 습관**: 문제가 생기면 RenderDoc으로 분석

---

## 🎓 추천 사전 지식

- C++ 문법 (클래스, 포인터, 참조)
- 기초 수학 (벡터, 행렬 - 문서에서 다룹니다)
- Win32 기초 (문서에서 다룹니다)

---

## 📜 라이센스

MIT License - 자유롭게 학습과 포트폴리오에 활용하세요.
