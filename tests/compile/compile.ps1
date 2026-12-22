# Compiles every example for the XIAO ESP32-C3 and ESP32-S3 with pinned versions.
# The profile is written to a temporary copy: arduino-lint 1.3.0 crashes on a
# sketch.yaml with "dir:" libraries, so none are kept in examples\.
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$work = Join-Path ([IO.Path]::GetTempPath()) ('mgrs-compile-' + [guid]::NewGuid().ToString('N'))
$boards = [ordered]@{
    c3 = 'esp32:esp32:XIAO_ESP32C3'
    s3 = 'esp32:esp32:XIAO_ESP32S3'  # not CDCOnBoot=cdc: on XIAO boards that turns USB serial off
}

$yaml = "profiles:`n"
foreach ($b in $boards.Keys) {
    $yaml += "  ${b}:`n    fqbn: $($boards[$b])`n    platforms:`n      - platform: esp32:esp32 (3.3.10)`n"
    $yaml += "    libraries:`n      - TinyGPSPlus (1.0.3)`n      - dir: $($root -replace '\\', '/')`n"
}

$failed = 0
try {
    foreach ($example in Get-ChildItem (Join-Path $root 'examples') -Directory) {
        $sketch = Join-Path $work $example.Name
        New-Item -ItemType Directory -Force $sketch | Out-Null
        Copy-Item (Join-Path $example.FullName '*') $sketch
        [IO.File]::WriteAllText((Join-Path $sketch 'sketch.yaml'), $yaml)
        foreach ($b in $boards.Keys) {
            arduino-cli compile --profile $b $sketch | Out-Null
            if ($LASTEXITCODE -eq 0) { "PASS  $b $($example.Name)" } else { "FAIL  $b $($example.Name)"; $failed++ }
        }
    }
}
finally {
    if (Test-Path $work) { Remove-Item -Recurse -Force $work }
}
exit $failed
