# 1단계: 런타임 골격

## 📋 이 단계에서 배우는 것

- Win32 윈도우 생성 및 관리
- 게임 메시지 루프 구현
- DX11 디바이스 및 컨텍스트 생성
- 스왑체인 설정
- 기본 Clear + Present

---

## 📚 필수 개념 학습

아래 문서들을 **순서대로** 읽고 이해하세요:

1. [C++ 핵심 문법 복습](../concepts/cpp-modern/01-cpp-basics-review.md)
2. [스마트 포인터와 RAII](../concepts/cpp-modern/02-smart-pointers-raii.md)
3. [Win32 윈도우 생성 심화](01-win32-window-deep.md)
4. [게임 루프 패턴](02-game-loop-patterns.md)
5. [DX11 초기화 이해](03-dx11-initialization.md)
6. [스왑체인과 렌더타겟](04-swapchain-rendertarget.md)
7. [프레임 타이밍](05-frame-timing.md)

---

## 🎯 구현 목표

이 단계가 끝나면:

1. ✅ 타이틀이 있는 윈도우가 표시됨
2. ✅ ESC 키로 종료 가능
3. ✅ 창 크기 조절 가능
4. ✅ 매 프레임 화면이 단색으로 클리어됨
5. ✅ FPS가 콘솔에 출력됨

---

## 📝 구현 순서

### Step 1: Window 클래스 구현
`src/Platform/Window.h`, `src/Platform/Window.cpp`

### Step 2: Timer 클래스 구현
`src/Core/Timer.h`, `src/Core/Timer.cpp`

### Step 3: Graphics 초기화 구현
`src/Renderer/Graphics.h`, `src/Renderer/Graphics.cpp`

### Step 4: Application 클래스 구현
`src/Core/Application.h`, `src/Core/Application.cpp`

### Step 5: main.cpp 완성
`src/main.cpp`

---

## ✅ 완료 체크리스트

- [ ] Window 클래스 구현 완료
- [ ] 메시지 처리 (WM_DESTROY, WM_SIZE, WM_KEYDOWN)
- [ ] Timer 클래스로 델타 타임 계산
- [ ] DX11 Device, Context 생성
- [ ] SwapChain 생성
- [ ] RenderTargetView 생성
- [ ] Clear 및 Present 동작
- [ ] 윈도우 리사이즈 시 백버퍼 재생성

---

## 🧪 테스트 방법

1. 프로그램 실행
2. 파란색 (또는 지정한 색) 화면이 표시되는지 확인
3. 창 크기를 변경해도 문제없는지 확인
4. ESC로 정상 종료되는지 확인
5. RenderDoc으로 캡처하여 Clear 호출 확인

---

## 💡 디버깅 팁

- **검은 화면**: RenderTargetView가 제대로 바인딩되었는지 확인
- **크래시**: COM 인터페이스 초기화 순서 확인
- **리사이즈 크래시**: ResizeBuffers 전에 렌더타겟 뷰 해제 확인

---

## 🎯 다음 단계

[2단계: Renderer 추상화](../phase-02-renderer/README.md)로 진행하세요.
