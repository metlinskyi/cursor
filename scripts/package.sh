#!/usr/bin/env bash
set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${root}/build"
config="${1:-Release}"

cmake -S "${root}" -B "${build_dir}" -DCMAKE_BUILD_TYPE="${config}"
cmake --build "${build_dir}" --config "${config}"
ctest --test-dir "${build_dir}" --build-config "${config}" --output-on-failure
cmake --build "${build_dir}" --config "${config}" --target package

echo "Packages written under ${build_dir}/"
ls -la "${build_dir}"/*.{deb,rpm,pkg,dmg,exe,zip,tar.gz} 2>/dev/null || true
