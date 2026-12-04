# Stop on PowerShell errors.
$ErrorActionPreference = "Stop"

# Use the script's location, regardless of where the project was moved.
$project_dir = $PSScriptRoot
$build_dir = Join-Path $project_dir "build-mingw"
$location_file = Join-Path $build_dir "project-location.txt"

# Check whether this build directory belongs to the current location.
$previous_location = ""
if (Test-Path $location_file) {
    $previous_location = (Get-Content $location_file -Raw).Trim()
}

# Remove generated build files only when the location changes.
if ($previous_location -ne $project_dir -and (Test-Path $build_dir)) {
    Remove-Item -LiteralPath $build_dir -Recurse -Force
}

# Configure using the current project location.
cmake -S "$project_dir" -B "$build_dir" `
    -G "MinGW Makefiles" `
    -DCMAKE_BUILD_TYPE=Release `
    -DOpenCV_DIR="C:/cpp_libs/opencv-install"

# Stop if configuration failed.
if ($LASTEXITCODE -ne 0) {
    exit $LASTEXITCODE
}

# Remember the location for future incremental builds.
Set-Content -LiteralPath $location_file -Value $project_dir

# Build the application.
cmake --build "$build_dir" --parallel 7
exit $LASTEXITCODE