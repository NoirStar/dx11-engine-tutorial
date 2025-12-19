# 셰이더 빌드 스크립트
# PowerShell에서 실행: .\compile_shaders.ps1

$FXC = "fxc.exe"  # Windows SDK에 포함

# 출력 폴더 생성
$OutDir = ".\compiled"
if (!(Test-Path $OutDir)) {
    New-Item -ItemType Directory -Path $OutDir | Out-Null
}

Write-Host "=== DX11 Shader Compilation ===" -ForegroundColor Cyan

# 버텍스 셰이더 컴파일
Write-Host "Compiling VertexShader.hlsl..." -ForegroundColor Yellow
& $FXC /T vs_5_0 /E main /Fo "$OutDir\VertexShader.cso" /Zi /Od VertexShader.hlsl
if ($LASTEXITCODE -eq 0) {
    Write-Host "  SUCCESS" -ForegroundColor Green
}
else {
    Write-Host "  FAILED" -ForegroundColor Red
}

# 픽셀 셰이더 컴파일
Write-Host "Compiling PixelShader.hlsl..." -ForegroundColor Yellow
& $FXC /T ps_5_0 /E main /Fo "$OutDir\PixelShader.cso" /Zi /Od PixelShader.hlsl
if ($LASTEXITCODE -eq 0) {
    Write-Host "  SUCCESS" -ForegroundColor Green
}
else {
    Write-Host "  FAILED" -ForegroundColor Red
}

Write-Host "`n=== Compilation Complete ===" -ForegroundColor Cyan
Write-Host "Output: $OutDir" -ForegroundColor Gray

# 컴파일 옵션 설명:
# /T vs_5_0    : Shader Model 5.0 버텍스 셰이더
# /T ps_5_0    : Shader Model 5.0 픽셀 셰이더
# /E main      : 진입점 함수 이름
# /Fo <file>   : 출력 파일 (.cso = Compiled Shader Object)
# /Zi          : 디버그 정보 포함
# /Od          : 최적화 비활성화 (디버그용)
# 
# 릴리스 빌드 옵션:
# /O3          : 최대 최적화
# /Qstrip_debug : 디버그 정보 제거
# /Qstrip_reflect : 리플렉션 정보 제거
