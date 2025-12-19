# 게임 루프 패턴

## 📋 개요

게임 루프는 게임 엔진의 심장입니다.
입력 처리, 로직 업데이트, 렌더링을 반복하는 핵심 구조를 배웁니다.

---

## 1. 기본 게임 루프

### 1.1 가장 단순한 형태

```cpp
while (isRunning) {
    ProcessInput();
    Update();
    Render();
}
```

**문제**: 컴퓨터 속도에 따라 게임 속도가 달라짐!

---

## 2. 시간 기반 루프

### 2.1 Delta Time

프레임 간 경과 시간을 측정하여 일관된 속도 유지:

```cpp
auto previousTime = std::chrono::high_resolution_clock::now();

while (isRunning) {
    auto currentTime = std::chrono::high_resolution_clock::now();
    float deltaTime = std::chrono::duration<float>(currentTime - previousTime).count();
    previousTime = currentTime;
    
    ProcessInput();
    Update(deltaTime);  // 경과 시간 전달
    Render();
}
```

### 2.2 Delta Time 사용

```cpp
void Player::Update(float deltaTime) {
    // 초당 5 유닛 이동
    float speed = 5.0f;
    position.x += speed * deltaTime;
    
    // 60 FPS: deltaTime ≈ 0.0167초 → 이동 ≈ 0.083
    // 30 FPS: deltaTime ≈ 0.0333초 → 이동 ≈ 0.167
    // 결과: 1초에 같은 거리 이동!
}
```

---

## 3. 고정 시간 간격 업데이트

### 3.1 문제: 가변 Delta Time

- **물리 시뮬레이션**: 큰 deltaTime에서 불안정
- **네트워크**: 결정론적 시뮬레이션 필요
- **재현성**: 디버깅이 어려움

### 3.2 해결: Fixed Time Step

```cpp
const float FIXED_DELTA = 1.0f / 60.0f;  // 60 Hz
float accumulator = 0.0f;

while (isRunning) {
    float deltaTime = CalculateDeltaTime();
    accumulator += deltaTime;
    
    ProcessInput();
    
    // 고정 간격으로 여러 번 업데이트 가능
    while (accumulator >= FIXED_DELTA) {
        FixedUpdate(FIXED_DELTA);  // 물리 등
        accumulator -= FIXED_DELTA;
    }
    
    // 보간 계수 계산
    float alpha = accumulator / FIXED_DELTA;
    
    Update(deltaTime);  // 일반 업데이트
    Render(alpha);      // 보간으로 부드럽게
}
```

### 3.3 보간 (Interpolation)

렌더링 시 물리 상태를 보간하여 부드러운 움직임:

```cpp
void Render(float alpha) {
    // 이전 상태와 현재 상태 사이를 보간
    Vector3 renderPosition = previousPosition * (1 - alpha) + currentPosition * alpha;
    DrawAt(renderPosition);
}
```

---

## 4. Timer 클래스 설계

### 4.1 인터페이스

```cpp
class Timer {
public:
    Timer();
    
    void Reset();           // 타이머 리셋
    void Tick();            // 매 프레임 호출
    
    float GetDeltaTime() const;   // 프레임 간 시간 (초)
    float GetTotalTime() const;   // 시작 후 총 시간 (초)
    uint64_t GetFrameCount() const;
    float GetFPS() const;
    
    // 일시정지 지원
    void Pause();
    void Resume();
    bool IsPaused() const;

private:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::duration<float>;
    
    TimePoint m_startTime;
    TimePoint m_previousTime;
    float m_deltaTime = 0.0f;
    float m_totalTime = 0.0f;
    uint64_t m_frameCount = 0;
    
    bool m_paused = false;
    TimePoint m_pauseTime;
    float m_pausedDuration = 0.0f;
};
```

### 4.2 구현 핵심

```cpp
void Timer::Tick() {
    if (m_paused) {
        m_deltaTime = 0.0f;
        return;
    }
    
    TimePoint currentTime = Clock::now();
    m_deltaTime = Duration(currentTime - m_previousTime).count();
    m_previousTime = currentTime;
    
    // 큰 스파이크 방지 (디버깅 중단점 등)
    if (m_deltaTime > 0.25f) {
        m_deltaTime = 0.25f;
    }
    
    m_totalTime += m_deltaTime;
    m_frameCount++;
}
```

---

## 5. FPS 계산

### 5.1 단순 방법

```cpp
float fps = 1.0f / deltaTime;
```

**문제**: 매 프레임 변동이 심함

### 5.2 이동 평균

```cpp
class FPSCounter {
public:
    void Update(float deltaTime) {
        m_samples[m_index] = deltaTime;
        m_index = (m_index + 1) % SAMPLE_COUNT;
        
        float sum = 0.0f;
        for (float sample : m_samples) {
            sum += sample;
        }
        m_averageDelta = sum / SAMPLE_COUNT;
    }
    
    float GetFPS() const {
        return 1.0f / m_averageDelta;
    }

private:
    static constexpr int SAMPLE_COUNT = 60;
    float m_samples[SAMPLE_COUNT] = {};
    int m_index = 0;
    float m_averageDelta = 0.016f;
};
```

### 5.3 주기적 업데이트

```cpp
class FPSCounter {
public:
    void Update(float deltaTime) {
        m_frameCount++;
        m_elapsed += deltaTime;
        
        if (m_elapsed >= 1.0f) {  // 1초마다 갱신
            m_fps = static_cast<float>(m_frameCount) / m_elapsed;
            m_frameCount = 0;
            m_elapsed = 0.0f;
        }
    }
    
    float GetFPS() const { return m_fps; }

private:
    int m_frameCount = 0;
    float m_elapsed = 0.0f;
    float m_fps = 0.0f;
};
```

---

## 6. 프레임 제한 (Frame Limiting)

### 6.1 왜 필요한가?

- **전력 절약**: 노트북, 모바일
- **발열 감소**: GPU 사용률 제한
- **티어링 방지**: VSync 없이도 가능

### 6.2 Sleep 기반

```cpp
const float TARGET_FPS = 60.0f;
const float TARGET_DELTA = 1.0f / TARGET_FPS;

while (isRunning) {
    auto frameStart = Clock::now();
    
    ProcessInput();
    Update(deltaTime);
    Render();
    
    // 목표 시간까지 대기
    auto frameEnd = Clock::now();
    float frameDuration = Duration(frameEnd - frameStart).count();
    
    if (frameDuration < TARGET_DELTA) {
        float sleepTime = TARGET_DELTA - frameDuration;
        std::this_thread::sleep_for(
            std::chrono::microseconds(static_cast<int>(sleepTime * 1000000))
        );
    }
}
```

**주의**: Sleep은 정확하지 않음 (OS 스케줄러 의존)

### 6.3 Busy Wait (더 정확하지만 CPU 사용)

```cpp
while (Duration(Clock::now() - frameStart).count() < TARGET_DELTA) {
    // 아무것도 안 함 (CPU 계속 사용)
}
```

### 6.4 하이브리드 방식

```cpp
float remaining = TARGET_DELTA - frameDuration;
if (remaining > 0.002f) {  // 2ms 이상 남으면 Sleep
    std::this_thread::sleep_for(
        std::chrono::microseconds(static_cast<int>((remaining - 0.002f) * 1000000))
    );
}
// 나머지는 busy wait
while (Duration(Clock::now() - frameStart).count() < TARGET_DELTA) {
    std::this_thread::yield();
}
```

---

## 7. VSync

### 7.1 개념

모니터 갱신과 동기화하여 티어링 방지:

```
VSync OFF:                    VSync ON:
┌─────────┐                  ┌─────────┐
│ Frame 1 │                  │ Frame 1 │
├─────────┤ ← 티어링!       ├─────────┤
│ Frame 2 │                  │         │
└─────────┘                  │ 대기... │
                             │         │
                             ├─────────┤
                             │ Frame 2 │
                             └─────────┘
```

### 7.2 DirectX에서 VSync

```cpp
// Present 시 SyncInterval 설정
swapChain->Present(1, 0);  // 1 = VSync ON
swapChain->Present(0, 0);  // 0 = VSync OFF
```

---

## 8. Application 클래스 설계

### 8.1 기본 구조

```cpp
class Application {
public:
    Application();
    virtual ~Application();
    
    void Run();
    void Quit();

protected:
    virtual void OnInitialize() {}
    virtual void OnUpdate(float deltaTime) {}
    virtual void OnRender() {}
    virtual void OnShutdown() {}
    virtual void OnResize(uint32_t width, uint32_t height) {}

private:
    void MainLoop();
    
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Timer> m_timer;
    bool m_running = false;
};
```

### 8.2 Run 메서드

```cpp
void Application::Run() {
    OnInitialize();
    
    m_running = true;
    m_timer->Reset();
    
    while (m_running) {
        if (!m_window->ProcessMessages()) {
            break;
        }
        
        m_timer->Tick();
        float deltaTime = m_timer->GetDeltaTime();
        
        OnUpdate(deltaTime);
        
        if (!m_window->IsMinimized()) {
            OnRender();
        }
    }
    
    OnShutdown();
}
```

---

## 9. 디버그 출력

### 9.1 타이틀바에 FPS 표시

```cpp
void Application::OnUpdate(float deltaTime) {
    // 0.5초마다 업데이트
    static float elapsed = 0.0f;
    elapsed += deltaTime;
    
    if (elapsed >= 0.5f) {
        elapsed = 0.0f;
        
        std::wstring title = std::format(
            L"DX11 Engine - FPS: {:.1f}  Frame Time: {:.2f}ms",
            m_timer->GetFPS(),
            deltaTime * 1000.0f
        );
        SetWindowText(m_window->GetHandle(), title.c_str());
    }
}
```

### 9.2 OutputDebugString 사용

```cpp
#include <format>

void DebugLog(std::wstring_view message) {
    OutputDebugStringW(std::format(L"[Engine] {}\n", message).c_str());
}

// 사용
DebugLog(std::format(L"Delta Time: {:.4f}", deltaTime));
```

---

## ✅ 구현 체크리스트

- [ ] Timer 클래스 구현
- [ ] Delta Time 계산
- [ ] 큰 Delta Time 스파이크 방지 (최대값 제한)
- [ ] FPS 계산 (이동 평균 또는 주기적)
- [ ] 일시정지/재개 지원
- [ ] 프레임 제한 (선택적)
- [ ] Application 클래스 기본 구조
- [ ] 타이틀바 FPS 표시

---

## 🔗 다음 문서

[DX11 초기화 이해](03-dx11-initialization.md)로 이동하세요.
