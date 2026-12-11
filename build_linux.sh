#!/usr/bin/env bash

# Stop on command failures, undefined variables, or failed pipelines.
set -euo pipefail

# Locate the project, regardless of the terminal's current directory.
project_dir="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$project_dir"

# Check the supported operating system.
if [[ ! -f /etc/os-release ]]; then
    echo "Cannot identify this operating system."
    exit 1
fi

source /etc/os-release

if [[ "${ID:-}" != "ubuntu" ]]; then
    echo "This script supports Ubuntu 22.04 and 24.04."
    exit 1
fi

case "${VERSION_ID:-}" in
    22.04|24.04) ;;
    *)
        echo "Unsupported Ubuntu version: ${VERSION_ID:-unknown}"
        echo "Use Ubuntu 22.04 or 24.04."
        exit 1
        ;;
esac

# Run the application as a normal desktop user.
if [[ "$(id -u)" -eq 0 ]]; then
    echo "Run this script without sudo."
    echo "It will request sudo only for dependency installation."
    exit 1
fi



if [[ ! -f CMakeLists.txt ]]; then
    echo "CMakeLists.txt was not found beside this script."
    exit 1
fi

# Install dependencies. 
# Packages required to build this project.
required_packages=(
    build-essential
    g++-12
    libstdc++-12-dev
    libstdc++6
    cmake
    libopencv-dev
)

missing_packages=()

# Collect only packages that are not installed.
for package in "${required_packages[@]}"; do
    if ! dpkg-query -W -f='${Status}' "$package" 2>/dev/null |
        grep -qx 'install ok installed'; then
        missing_packages+=("$package")
    fi
done

if (( ${#missing_packages[@]} > 0 )); then
    # Refresh package lists, then install only missing dependencies.
    sudo apt-get update

    sudo apt-get install -y --no-install-recommends \
        "${missing_packages[@]}"
else
    echo "All required packages are already installed."
fi

# Check that the selected runtime provides the required ABI version.
runtime_library="$(/usr/bin/g++-12 -print-file-name=libstdc++.so)"

if ! grep -aF 'GLIBCXX_3.4.30' "$runtime_library" >/dev/null; then
    echo "GCC 12's C++ runtime lacks GLIBCXX_3.4.30."
    echo "Check for conflicting compiler or runtime installations."
    exit 1
fi

# Keep this build separate from Windows and older compiler builds.
build_dir="$project_dir/build-linux-gcc12"

# Configure using an explicit compiler and the system OpenCV 4 package.
cmake -S "$project_dir" -B "$build_dir" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CXX_COMPILER=/usr/bin/g++-12 \
    -DCMAKE_CXX_STANDARD=20 \
    -DCMAKE_CXX_STANDARD_REQUIRED=ON \
    -DCMAKE_CXX_EXTENSIONS=OFF \
    -DOpenCV_DIR="/usr/lib/$(/usr/bin/g++-12 -dumpmachine)/cmake/opencv4"

# Limit parallel compilation to reduce memory usage.
cmake --build "$build_dir" --parallel "${BUILD_JOBS:-2}"

# Check the expected executable before launching.
executable="$build_dir/motiontrack_demo"

if [[ ! -x "$executable" ]]; then
    echo "Expected executable was not produced: $executable"
    exit 1
fi

exec "$executable"