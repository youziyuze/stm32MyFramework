$ErrorActionPreference = 'Stop'

$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$gcc = (Get-Command gcc -ErrorAction Stop).Source
$out = Join-Path $PSScriptRoot 'framework_tests.exe'

$arguments = @(
    '-std=c99',
    '-Wall',
    '-Wextra',
    '-Werror',
    '-pedantic',
    "-I$root\bsp\common\inc",
    "-I$root\bsp\inc",
    "-I$root\module\inc",
    "$root\bsp\common\src\bsp_err.c",
    "$root\bsp\common\src\bsp_check.c",
    "$root\bsp\common\src\bsp_log.c",
    "$root\module\src\mod_gray.c",
    "$PSScriptRoot\test_main.c",
    '-o',
    $out
)

& $gcc @arguments
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

& $out
exit $LASTEXITCODE
