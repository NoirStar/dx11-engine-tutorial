#pragma once

// ============================================================================
// 공통 헤더 파일
// 자주 사용되는 헤더들을 모아둔 파일입니다.
// ============================================================================

// ============================================================================
// Windows 헤더 (DirectX보다 먼저!)
// ============================================================================
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <Windows.h>

// ============================================================================
// DirectX 11 헤더
// ============================================================================
#include <DirectXMath.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dxgi.h>

// ============================================================================
// ComPtr (스마트 포인터)
// ============================================================================
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

// ============================================================================
// C++ 표준 라이브러리
// ============================================================================
#include <array>
#include <chrono>
#include <cstdint>
#include <format>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

// ============================================================================
// DirectX 네임스페이스
// ============================================================================
using namespace DirectX;

// ============================================================================
// 유틸리티 매크로
// ============================================================================

// HRESULT 체크 및 예외 발생
#ifndef THROW_IF_FAILED
#define THROW_IF_FAILED(hr)                                                                                            \
    if (FAILED(hr))                                                                                                    \
    {                                                                                                                  \
        throw std::runtime_error(std::format("DirectX Error at {}:{} - HRESULT: {:#x}", __FILE__, __LINE__,            \
                                             static_cast<unsigned int>(hr)));                                          \
    }
#endif

// 디버그 로그 (디버그 빌드에서만)
#ifdef _DEBUG
#define DEBUG_LOG(msg) OutputDebugStringW((std::wstring(L"[Engine] ") + msg + L"\n").c_str())
#else
#define DEBUG_LOG(msg)
#endif

// 배열 크기 계산
#ifndef ARRAYSIZE
#define ARRAYSIZE(arr) (sizeof(arr) / sizeof(arr[0]))
#endif

// ============================================================================
// 타입 별칭 (가독성 향상)
// ============================================================================
using uint8 = std::uint8_t;
using uint16 = std::uint16_t;
using uint32 = std::uint32_t;
using uint64 = std::uint64_t;
using int8 = std::int8_t;
using int16 = std::int16_t;
using int32 = std::int32_t;
using int64 = std::int64_t;
