#pragma once

#include "Core/Common.h"
#include <chrono>

// ============================================================================
// Timer 클래스
// 프레임 시간 측정, 델타 타임 계산을 담당합니다.
// ============================================================================
//
// 📖 학습 포인트:
//   - std::chrono를 이용한 고해상도 시간 측정
//   - 게임 루프에서 Delta Time의 역할
//   - 일시정지/재개 기능 구현
//
// ============================================================================

class Timer
{
  public:
    Timer();

    // 타이머 초기화
    void Reset();

    // 매 프레임 호출하여 시간 갱신
    void Tick();

    // 일시정지/재개
    void Pause();
    void Resume();

    // 접근자
    float GetDeltaTime() const
    {
        return m_deltaTime;
    }
    float GetTotalTime() const
    {
        return m_totalTime;
    }
    uint64 GetFrameCount() const
    {
        return m_frameCount;
    }
    bool IsPaused() const
    {
        return m_paused;
    }

  private:
    // ========================================================================
    // TODO: 타입 별칭 정의
    // ========================================================================
    // 힌트: std::chrono의 high_resolution_clock 사용
    // 힌트: time_point와 duration 타입 별칭이 필요
    // 힌트: duration<float>를 사용하면 초 단위 float으로 변환 가능

    using Clock = std::chrono::high_resolution_clock;
    // TODO: TimePoint 타입 정의 (Clock::time_point)
    // TODO: Duration 타입 정의 (std::chrono::duration<float>)

    // ========================================================================
    // 멤버 변수
    // ========================================================================
    // TODO: 필요한 멤버 변수들을 추가하세요
    // 힌트:
    //   - 시작 시간, 이전 프레임 시간
    //   - 일시정지 시작 시간
    //   - deltaTime, totalTime
    //   - 프레임 카운트
    //   - 일시정지 상태 플래그

    float m_deltaTime = 0.0f;
    float m_totalTime = 0.0f;
    uint64 m_frameCount = 0;
    bool m_paused = false;
};
