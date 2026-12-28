param(
    [string]$OutputDirectory = (Join-Path $PSScriptRoot "..\data")
)

$ErrorActionPreference = "Stop"
$manifestPath = Join-Path $PSScriptRoot "manifest.txt"
if (-not (Test-Path -LiteralPath $manifestPath)) {
    throw "Missing manifest.txt"
}

New-Item -ItemType Directory -Force -Path $OutputDirectory | Out-Null

foreach ($sourceName in @("package.ini", "paklist.ini", "musiclist.txt")) {
    $sourcePath = if ($sourceName -eq "package.ini") {
        Join-Path (Join-Path $PSScriptRoot "..") "package.ini"
    } elseif ($sourceName -eq "paklist.ini") {
        Join-Path (Join-Path $PSScriptRoot "..") "data\paklist.ini"
    } else {
        Join-Path (Join-Path $PSScriptRoot "..") "data\musiclist.txt"
    }
    if (Test-Path -LiteralPath $sourcePath) {
        Copy-Item -LiteralPath $sourcePath -Destination $OutputDirectory -Force
    }
}

$lines = Get-Content -LiteralPath $manifestPath
if ($lines.Count -eq 0 -or $lines[0] -ne "PAK_SPLIT_MANIFEST_V1") {
    throw "Unsupported split manifest"
}

foreach ($line in $lines | Select-Object -Skip 1) {
    if ([string]::IsNullOrWhiteSpace($line)) {
        continue
    }
    $fields = $line.Split('|')
    $pakName = $fields[0]
    $expectedSize = [long]$fields[1]
    $expectedHash = $fields[2]
    $outputPath = Join-Path $OutputDirectory $pakName
    $writer = [System.IO.File]::Create($outputPath)
    try {
        foreach ($partName in $fields[3].Split(',')) {
            $reader = [System.IO.File]::OpenRead((Join-Path $PSScriptRoot $partName))
            try {
                $reader.CopyTo($writer)
            } finally {
                $reader.Dispose()
            }
        }
    } finally {
        $writer.Dispose()
    }
    $actualSize = (Get-Item -LiteralPath $outputPath).Length
    $actualHash = (Get-FileHash -LiteralPath $outputPath -Algorithm SHA256).Hash
    if ($actualSize -ne $expectedSize -or $actualHash -ne $expectedHash) {
        throw "Integrity check failed: $pakName"
    }
    Write-Host "Restored $pakName"
}
