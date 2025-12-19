cmake_minimum_required(VERSION 3.20)
project(DX11Engine VERSION 1.0 LANGUAGES CXX)

# ============================================================================
# C++ 표준 설정
# ============================================================================
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ============================================================================
# 출력 디렉터리 설정
# ============================================================================
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ============================================================================
# 소스 파일 수집
# ============================================================================
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/*.h"
)

# ============================================================================
# 실행 파일 생성 (WIN32 = Windows 서브시스템)
# ============================================================================
add_executable(${PROJECT_NAME} WIN32 ${SOURCES})

# ============================================================================
# DirectX 11 라이브러리 링크
# ============================================================================
target_link_libraries(${PROJECT_NAME} PRIVATE
    d3d11
    dxgi
    d3dcompiler
    dxguid
)

# ============================================================================
# 포함 디렉터리
# ============================================================================
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)

# ============================================================================
# 컴파일 옵션
# ============================================================================
if(MSVC)
    # 유니코드 사용
    target_compile_definitions(${PROJECT_NAME} PRIVATE 
        UNICODE 
        _UNICODE
        NOMINMAX            # Windows.h의 min/max 매크로 비활성화
        WIN32_LEAN_AND_MEAN # 불필요한 Windows 헤더 제외
    )
    
    # 경고 레벨 4, 경고를 에러로 처리
    target_compile_options(${PROJECT_NAME} PRIVATE 
        /W4 
        /WX
        /permissive-    # 표준 준수 모드
        /Zc:__cplusplus # 올바른 __cplusplus 매크로 값
    )
    
    # Debug에서는 콘솔도 표시 (디버깅 편의)
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS_DEBUG "/SUBSYSTEM:CONSOLE /ENTRY:wWinMainCRTStartup"
        LINK_FLAGS_RELEASE "/SUBSYSTEM:WINDOWS"
        LINK_FLAGS_RELWITHDEBINFO "/SUBSYSTEM:WINDOWS"
        LINK_FLAGS_MINSIZEREL "/SUBSYSTEM:WINDOWS"
    )
endif()

# ============================================================================
# 셰이더 파일 복사 (빌드 후)
# ============================================================================
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
    COMMENT "Copying shaders..."
)

# ============================================================================
# 에셋 파일 복사 (빌드 후)
# ============================================================================
if(EXISTS "${CMAKE_SOURCE_DIR}/assets")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
        COMMENT "Copying assets..."
    )
endif()
