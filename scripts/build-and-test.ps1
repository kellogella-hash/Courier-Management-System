$env:Path = "C:\msys64\ucrt64\bin;" + $env:Path
cmake -S . -B build-windows -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=g++
if ($LASTEXITCODE -ne 0) { exit 1 }
cmake --build build-windows --parallel
if ($LASTEXITCODE -ne 0) { exit 1 }
ctest --test-dir build-windows --output-on-failure
exit $LASTEXITCODE
