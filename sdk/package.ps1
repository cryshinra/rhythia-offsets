$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
$sdkRoot = $PSScriptRoot
$outputDirectory = Join-Path (Split-Path $sdkRoot -Parent) 'public/downloads'
[IO.Directory]::CreateDirectory($outputDirectory) | Out-Null
$outputFile = Join-Path $outputDirectory 'RhythiaSDK.zip'
$relativeFiles = @(
    'CMakeLists.txt', 'build.cmd', 'package.ps1', 'README.md', 'LICENSE',
    'include/rhythia/Client.hpp', 'include/rhythia/Offsets.hpp',
    'include/rhythia/WindowsProcess.hpp', 'src/Client.cpp', 'src/WindowsProcess.cpp',
    'examples/snapshot.cpp', 'tests/client_tests.cpp', 'docs/server-and-rules.md'
)
foreach ($relative in $relativeFiles) {
    if (-not (Test-Path -LiteralPath (Join-Path $sdkRoot $relative) -PathType Leaf)) {
        throw "Missing source file: $relative"
    }
}
$stream = [IO.File]::Open($outputFile, [IO.FileMode]::Create)
try {
    $archive = New-Object IO.Compression.ZipArchive($stream, [IO.Compression.ZipArchiveMode]::Create, $true)
    try {
        foreach ($relative in $relativeFiles) {
            $entry = $archive.CreateEntry('RhythiaSDK/' + $relative, [IO.Compression.CompressionLevel]::Optimal)
            $entry.LastWriteTime = [DateTimeOffset]::Parse('2026-10-30T00:00:00Z')
            $destination = $entry.Open()
            try {
                $source = [IO.File]::OpenRead((Join-Path $sdkRoot $relative))
                try { $source.CopyTo($destination) } finally { $source.Dispose() }
            } finally { $destination.Dispose() }
        }
    } finally { $archive.Dispose() }
} finally { $stream.Dispose() }
Write-Output $outputFile
Get-FileHash -LiteralPath $outputFile -Algorithm SHA256 | Select-Object Hash
