// ============================================================================
// main.cpp
// DX11 엔진 진입점
// ============================================================================
//
// 📖 학습 포인트:
//   - wWinMain vs main 차이점
//   - Windows 애플리케이션 진입점
//   - 예외 처리 전략
//   - 메모리 누수 감지 (CRT Debug)
//
// ============================================================================

#include "Application/Application.h"
#include <exception>

// CRT 메모리 누수 감지 (디버그 빌드 전용)
#if defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

// ============================================================================
// 커스텀 애플리케이션 (예시)
// ============================================================================
class MyApp : public Application
{
  public:
    MyApp() : Application(CreateDesc())
    {
    }

  private:
    static Desc CreateDesc()
    {
        Desc desc;
        desc.title = L"DX11 Engine - Phase 1";
        desc.width = 1280;
        desc.height = 720;
        desc.vsync = true;
        return desc;
    }

  protected:
    // TODO: OnInitialize 오버라이드
    // 힌트: 여기서 셰이더 로드, 메시 생성 등 초기화 수행
    void OnInitialize() override
    {
        // 예: 셰이더 컴파일
        // 예: 버텍스 버퍼 생성
        // 예: 상수 버퍼 생성
    }

    // TODO: OnUpdate 오버라이드
    // 힌트: 게임 로직, 입력 처리, 물리 시뮬레이션 등
    void OnUpdate(float deltaTime) override
    {
        (void)deltaTime;

        // 예: 카메라 이동
        // 예: 오브젝트 회전
        // 예: 애니메이션 업데이트
    }

    // TODO: OnRender 오버라이드
    // 힌트: 실제 렌더링 커맨드
    void OnRender() override
    {
        // BeginFrame은 Application에서 이미 호출됨

        // 예: 셰이더 바인딩
        // 예: 버텍스 버퍼 바인딩
        // 예: Draw 호출

        // EndFrame은 Application에서 호출됨
    }

    // TODO: OnShutdown 오버라이드
    // 힌트: 리소스 해제
    void OnShutdown() override
    {
        // 예: 커스텀 리소스 해제
    }

    // TODO: OnResize 오버라이드
    // 힌트: 종횡비 의존 객체 업데이트 (예: 카메라 프로젝션)
    void OnResize(uint32 width, uint32 height) override
    {
        (void)width;
        (void)height;

        // 예: 프로젝션 행렬 재계산
    }
};

// ============================================================================
// Windows 애플리케이션 진입점
// ============================================================================
int WINAPI wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine,
                    _In_ int nCmdShow)
{
    // 사용하지 않는 매개변수 경고 억제
    (void)hInstance;
    (void)hPrevInstance;
    (void)lpCmdLine;
    (void)nCmdShow;

    // TODO: 디버그 빌드에서 메모리 누수 감지 활성화
    //
    // #if defined(_DEBUG)
    // _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    // #endif

    // TODO: 예외 처리와 함께 애플리케이션 실행
    //
    // 힌트: try-catch로 예외 처리
    //
    // try {
    //     MyApp app;
    //     return app.Run();
    // }
    // catch (const std::exception& e) {
    //     // 예외를 메시지 박스로 표시
    //     MessageBoxA(nullptr, e.what(), "Error", MB_OK | MB_ICONERROR);
    //     return -1;
    // }
    // catch (...) {
    //     MessageBoxA(nullptr, "Unknown error occurred", "Error", MB_OK | MB_ICONERROR);
    //     return -1;
    // }

    return 0;
}

// ============================================================================
// 콘솔 애플리케이션용 진입점 (대체)
// ============================================================================
// CMake에서 WIN32_EXECUTABLE을 OFF로 설정하면 이 진입점 사용
// 디버깅 시 콘솔 출력을 보려면 이 방식 사용
//
// int main(int argc, char* argv[]) {
//     (void)argc;
//     (void)argv;
//
//     try {
//         MyApp app;
//         return app.Run();
//     }
//     catch (const std::exception& e) {
//         std::cerr << "Error: " << e.what() << std::endl;
//         return -1;
//     }
// }
