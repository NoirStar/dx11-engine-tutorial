# 프레임 타이밍과 성능 측정

## 📋 개요

프레임 시간 측정, FPS 계산, 성능 프로파일링의 기초를 배웁니다.
안정적인 게임 루프를 위한 필수 지식입니다.

---

## 1. 고해상도 타이머

### 1.1 std::chrono 사용

```cpp
#include <chrono>

using Clock = std::chrono::high_resolution_clock;
using TimePoint = Clock::time_point;
using Duration = std::chrono::duration<float>;

TimePoint start = Clock::now();
// ... 작업 ...
TimePoint end = Clock::now();

float elapsed = Duration(end - start).count();  // 초 단위
```

### 1.2 Windows QueryPerformanceCounter

더 직접적인 방법 (std::chrono 내부에서도 이걸 사용):

```cpp
LARGE_INTEGER frequency;
QueryPerformanceFrequency(&frequency);  // 초당 틱 수

LARGE_INTEGER start, end;
QueryPerformanceCounter(&start);
// ... 작업 ...
QueryPerformanceCounter(&end);

double elapsed = static_cast<double>(end.QuadPart - start.QuadPart) 
                 / frequency.QuadPart;
```

---

## 2. Timer 클래스 완전 구현

```cpp
class Timer {
public:
    Timer() {
        Reset();
    }
    
    void Reset() {
        m_startTime = Clock::now();
        m_previousTime = m_startTime;
        m_deltaTime = 0.0f;
        m_totalTime = 0.0f;
        m_frameCount = 0;
        m_paused = false;
        m_pausedDuration = 0.0f;
    }
    
    void Tick() {
        if (m_paused) {
            m_deltaTime = 0.0f;
            return;
        }
        
        TimePoint currentTime = Clock::now();
        m_deltaTime = Duration(currentTime - m_previousTime).count();
        m_previousTime = currentTime;
        
        // 큰 스파이크 방지 (디버깅, 창 드래그 등)
        if (m_deltaTime > 0.25f) {
            m_deltaTime = 0.25f;
        }
        
        // 음수 방지 (시간 역행)
        if (m_deltaTime < 0.0f) {
            m_deltaTime = 0.0f;
        }
        
        m_totalTime += m_deltaTime;
        m_frameCount++;
    }
    
    void Pause() {
        if (!m_paused) {
            m_pauseTime = Clock::now();
            m_paused = true;
        }
    }
    
    void Resume() {
        if (m_paused) {
            TimePoint resumeTime = Clock::now();
            m_pausedDuration += Duration(resumeTime - m_pauseTime).count();
            m_previousTime = resumeTime;
            m_paused = false;
        }
    }
    
    float GetDeltaTime() const { return m_deltaTime; }
    float GetTotalTime() const { return m_totalTime; }
    uint64_t GetFrameCount() const { return m_frameCount; }
    bool IsPaused() const { return m_paused; }

private:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::duration<float>;
    
    TimePoint m_startTime;
    TimePoint m_previousTime;
    TimePoint m_pauseTime;
    
    float m_deltaTime = 0.0f;
    float m_totalTime = 0.0f;
    float m_pausedDuration = 0.0f;
    uint64_t m_frameCount = 0;
    bool m_paused = false;
};
```

---

## 3. FPS 카운터

### 3.1 주기적 업데이트 방식

```cpp
class FPSCounter {
public:
    void Update(float deltaTime) {
        m_frameCount++;
        m_elapsed += deltaTime;
        
        // 1초마다 갱신
        if (m_elapsed >= 1.0f) {
            m_fps = static_cast<float>(m_frameCount) / m_elapsed;
            m_avgFrameTime = m_elapsed / m_frameCount * 1000.0f;  // ms
            
            m_frameCount = 0;
            m_elapsed = 0.0f;
        }
    }
    
    float GetFPS() const { return m_fps; }
    float GetAverageFrameTime() const { return m_avgFrameTime; }

private:
    uint32_t m_frameCount = 0;
    float m_elapsed = 0.0f;
    float m_fps = 0.0f;
    float m_avgFrameTime = 0.0f;
};
```

### 3.2 이동 평균 방식

```cpp
class SmoothFPSCounter {
public:
    void Update(float deltaTime) {
        m_samples[m_index] = deltaTime;
        m_index = (m_index + 1) % SAMPLE_COUNT;
        
        if (m_sampleCount < SAMPLE_COUNT) {
            m_sampleCount++;
        }
    }
    
    float GetFPS() const {
        float sum = 0.0f;
        for (uint32_t i = 0; i < m_sampleCount; i++) {
            sum += m_samples[i];
        }
        float avg = sum / m_sampleCount;
        return avg > 0.0f ? 1.0f / avg : 0.0f;
    }
    
    float GetAverageFrameTime() const {
        float sum = 0.0f;
        for (uint32_t i = 0; i < m_sampleCount; i++) {
            sum += m_samples[i];
        }
        return (sum / m_sampleCount) * 1000.0f;  // ms
    }

private:
    static constexpr uint32_t SAMPLE_COUNT = 60;
    float m_samples[SAMPLE_COUNT] = {};
    uint32_t m_index = 0;
    uint32_t m_sampleCount = 0;
};
```

---

## 4. 프레임 통계 표시

### 4.1 타이틀바 업데이트

```cpp
void Application::UpdateWindowTitle() {
    static float elapsed = 0.0f;
    elapsed += m_timer->GetDeltaTime();
    
    // 0.5초마다 업데이트 (너무 자주 하면 성능 영향)
    if (elapsed >= 0.5f) {
        elapsed = 0.0f;
        
        std::wstring title = std::format(
            L"{} | FPS: {:.1f} | Frame: {:.2f}ms | GPU: {}",
            m_appTitle,
            m_fpsCounter->GetFPS(),
            m_fpsCounter->GetAverageFrameTime(),
            m_gpuName
        );
        
        SetWindowText(m_window->GetHandle(), title.c_str());
    }
}
```

### 4.2 디버그 오버레이 (나중에)

ImGui 등을 사용하여 화면에 직접 표시.

---

## 5. 프레임 제한

### 5.1 목표 FPS 유지

```cpp
class FrameLimiter {
public:
    void SetTargetFPS(float fps) {
        m_targetDelta = 1.0f / fps;
    }
    
    void BeginFrame() {
        m_frameStart = Clock::now();
    }
    
    void EndFrame() {
        TimePoint frameEnd = Clock::now();
        float frameDuration = Duration(frameEnd - m_frameStart).count();
        
        if (frameDuration < m_targetDelta) {
            float sleepTime = m_targetDelta - frameDuration;
            
            // 대부분을 Sleep으로
            if (sleepTime > 0.002f) {
                std::this_thread::sleep_for(
                    std::chrono::microseconds(
                        static_cast<int>((sleepTime - 0.001f) * 1000000)
                    )
                );
            }
            
            // 나머지는 busy wait (정확도를 위해)
            while (Duration(Clock::now() - m_frameStart).count() < m_targetDelta) {
                std::this_thread::yield();
            }
        }
    }

private:
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = Clock::time_point;
    using Duration = std::chrono::duration<float>;
    
    TimePoint m_frameStart;
    float m_targetDelta = 1.0f / 60.0f;
};
```

---

## 6. 간단한 프로파일러

### 6.1 스코프 기반 타이밍

```cpp
class ScopedTimer {
public:
    ScopedTimer(const char* name) 
        : m_name(name)
        , m_start(Clock::now()) 
    {}
    
    ~ScopedTimer() {
        float elapsed = Duration(Clock::now() - m_start).count() * 1000.0f;
        // 디버그 출력
        OutputDebugStringA(
            std::format("[Profile] {}: {:.3f}ms\n", m_name, elapsed).c_str()
        );
    }

private:
    using Clock = std::chrono::high_resolution_clock;
    using Duration = std::chrono::duration<float>;
    
    const char* m_name;
    Clock::time_point m_start;
};

// 사용법
void SomeFunction() {
    ScopedTimer timer("SomeFunction");
    // ... 코드 ...
}  // 스코프 끝에서 자동으로 시간 출력
```

### 6.2 매크로로 더 편하게

```cpp
#ifdef _DEBUG
    #define PROFILE_SCOPE(name) ScopedTimer _timer##__LINE__(name)
    #define PROFILE_FUNCTION() ScopedTimer _timer##__LINE__(__FUNCTION__)
#else
    #define PROFILE_SCOPE(name)
    #define PROFILE_FUNCTION()
#endif

// 사용
void Update() {
    PROFILE_FUNCTION();  // "Update: 0.123ms" 출력
    
    {
        PROFILE_SCOPE("Physics");
        // 물리 계산...
    }
    
    {
        PROFILE_SCOPE("AI");
        // AI 처리...
    }
}
```

---

## 7. 프레임 그래프

### 7.1 히스토리 저장

```cpp
class FrameTimeHistory {
public:
    void AddSample(float frameTime) {
        m_samples[m_writeIndex] = frameTime;
        m_writeIndex = (m_writeIndex + 1) % MAX_SAMPLES;
    }
    
    // 최근 N개 샘플 가져오기 (그래프 그리기용)
    std::vector<float> GetSamples(uint32_t count) const {
        std::vector<float> result(count);
        int readIndex = (m_writeIndex - count + MAX_SAMPLES) % MAX_SAMPLES;
        
        for (uint32_t i = 0; i < count; i++) {
            result[i] = m_samples[(readIndex + i) % MAX_SAMPLES];
        }
        return result;
    }
    
    float GetMin() const { /* 최솟값 계산 */ }
    float GetMax() const { /* 최댓값 계산 */ }
    float GetAverage() const { /* 평균 계산 */ }

private:
    static constexpr uint32_t MAX_SAMPLES = 120;
    float m_samples[MAX_SAMPLES] = {};
    uint32_t m_writeIndex = 0;
};
```

---

## 8. 프레임 예산

### 8.1 개념

60 FPS를 유지하려면 한 프레임에 16.67ms가 예산:

```
16.67ms 프레임 예산
├── Update:    2ms (12%)
├── Physics:   3ms (18%)
├── Rendering: 8ms (48%)
├── UI:        1ms (6%)
└── 여유:      2.67ms (16%)
```

### 8.2 예산 초과 감지

```cpp
void Application::OnUpdate(float deltaTime) {
    constexpr float BUDGET_WARNING = 14.0f;  // ms
    constexpr float BUDGET_CRITICAL = 16.0f;
    
    float frameTimeMs = deltaTime * 1000.0f;
    
    if (frameTimeMs > BUDGET_CRITICAL) {
        // 심각: 60 FPS 불가
        OutputDebugStringW(
            std::format(L"[CRITICAL] Frame budget exceeded: {:.2f}ms\n", 
                        frameTimeMs).c_str()
        );
    } else if (frameTimeMs > BUDGET_WARNING) {
        // 경고: 여유 없음
        OutputDebugStringW(
            std::format(L"[WARNING] Frame budget tight: {:.2f}ms\n", 
                        frameTimeMs).c_str()
        );
    }
}
```

---

## ✅ 구현 체크리스트

- [ ] Timer 클래스 구현
- [ ] Delta Time 계산
- [ ] 큰 스파이크 방지 (최대값 제한)
- [ ] 일시정지/재개 지원
- [ ] FPS 카운터 구현
- [ ] 타이틀바에 FPS 표시
- [ ] (선택) 프레임 제한
- [ ] (선택) 스코프 기반 프로파일러

---

## 🔗 다음 단계

1단계의 모든 문서를 읽었다면, 이제 코드를 작성할 차례입니다!
`src/` 폴더의 TODO를 따라 구현을 시작하세요.

완료 후 [2단계: Renderer 추상화](../phase-02-renderer/README.md)로 진행하세요.
