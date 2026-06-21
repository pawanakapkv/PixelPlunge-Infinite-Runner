$ErrorActionPreference = "Stop"
Write-Host "Creating Release folder..."
mkdir Release -ErrorAction SilentlyContinue | Out-Null

Write-Host "Copying engine.exe and SFML DLLs..."
cp bin/engine.exe Release/
cp bin/*.dll Release/

Write-Host "Hunting for MinGW/UCRT dependencies..."
$ldd_output = ldd bin/engine.exe
foreach ($line in $ldd_output) {
    if ($line -match '=> (/ucrt64/bin/.*\.dll)') {
        $dll_path = 'C:/msys64' + $matches[1]
        if (Test-Path $dll_path) {
            Write-Host "Found dependency: $dll_path"
            cp $dll_path Release/
        }
    }
}

Write-Host "Zipping everything up into CppInfiniteRunner.zip..."
if (Test-Path CppInfiniteRunner.zip) {
    Remove-Item CppInfiniteRunner.zip
}
Compress-Archive -Path Release/* -DestinationPath CppInfiniteRunner.zip

Write-Host "Packaging complete!"
