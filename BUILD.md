# Building the Project

This project uses standard SYCL 2020 and a compiler-agnostic CMakeLists.txt. You can build and run it across macOS, Linux, and Windows using either AdaptiveCpp or Intel oneAPI DPC++.

## Prerequisites

- CMake 3.24 or newer
- C++17 or newer compatible host compiler (Clang, GCC, or MSVC)
- Ninja (recommended on Windows, optional on Linux/macOS)
- A SYCL 2020 Implementation (choose one based on your OS and hardware below)

## Installing a SYCL Compiler

### macOS (Apple Silicon & Intel)

Install AdaptiveCpp via Homebrew (targets your Mac's CPU using OpenMP):

```bash
brew install adaptivecpp
```

(Optional: To target Apple Silicon GPUs via Metal, you must build AdaptiveCpp from source with `-DWITH_METAL_BACKEND=ON` and Apple's metal-cpp headers.)

### Linux (Ubuntu / Debian)

You can install either AdaptiveCpp or Intel oneAPI DPC++:

#### Option A: AdaptiveCpp (CPU, NVIDIA CUDA, or AMD ROCm)

```bash
wget -qO - https://uni-heidelberg.de | sudo gpg --dearmor -o /usr/share/keyrings/adaptivecpp-archive-keyring.gpg
echo "deb [signed-by=/usr/share/keyrings/adaptivecpp-archive-keyring.gpg] https://uni-heidelberg.de ubuntu main" | sudo tee /etc/apt/sources.list.d/adaptivecpp.list
sudo apt-get update
sudo apt-get install -y adaptivecpp
```

#### Option B: Intel oneAPI DPC++ (CPU, Intel GPU, NVIDIA/AMD via plugins)

```bash
wget -O- https://intel.com | gpg --dearmor | sudo tee /usr/share/keyrings/oneapi-archive-keyring.gpg > /dev/null
echo "deb [signed-by=/usr/share/keyrings/oneapi-archive-keyring.gpg] https://intel.com all main" | sudo tee /etc/apt/sources.list.d/oneAPI.list
sudo apt-get update
sudo apt-get install -y intel-oneapi-compiler-dpcpp-cpp intel-oneapi-runtime-opencl intel-oneapi-runtime-tbb
```

### Windows

Download and install the Intel oneAPI DPC++/C++ Compiler (which includes the OpenCL and TBB CPU runtimes) from Intel's website, or run the silent installer:

```powershell
w_dpcpp-cpp-compiler_offline.exe -a --silent --eula accept --components intel.oneapi.win.dpcpp-compiler
```

2. Building the Project

Always build in Release mode when benchmarking performance.

With AdaptiveCpp (macOS & Linux)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

(If using CMake Presets: `cmake --preset release && cmake --build --preset release`)

With Intel oneAPI DPC++ (Linux)

Load the oneAPI environment variables first, then pass CXX=icpx:

```bash
source /opt/intel/oneapi/setvars.sh
CXX=icpx cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

With Intel oneAPI DPC++ (Windows)

Open a Command Prompt (cmd.exe), initialize the oneAPI environment, and build with Ninja:

```cmd
call "C:\Program Files (x86)\Intel\oneAPI\setvars.bat"
cmake -B build -G Ninja -DCMAKE_CXX_COMPILER=icx -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

3. Running on Different Hardware Targets

SYCL selects the best available accelerator by default (sycl::default_selector_v). You can override the target device at compile time or runtime without modifying the C++ source code.

AdaptiveCpp Targets

Run with default target (omp on macOS Homebrew, generic on Linux):

```bash
./build/matmul
```

Run with default target (omp on macOS Homebrew, generic on Linux):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DACPP_TARGETS="cuda:sm_86"
cmake --build build --parallel
./build/matmul
```

Compile specifically for an AMD GPU (e.g., RDNA2 gfx1030):

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DACPP_TARGETS="hip:gfx1030"
cmake --build build --parallel
./build/matmul
```

Switch between GPU and CPU at runtime (when built with -DACPP_TARGETS="generic"):

```bash
ACPP_VISIBILITY_MASK="cuda" ./build/matmul   # Force NVIDIA GPU
ACPP_VISIBILITY_MASK="hip" ./build/matmul    # Force AMD GPU
ACPP_VISIBILITY_MASK="omp" ./build/matmul    # Force CPU
```

Inspect detected devices and backends:

```bash
acpp-info
```

Intel oneAPI DPC++ Targets

Use the ONEAPI_DEVICE_SELECTOR environment variable at runtime:
Run on Intel GPU (Level Zero backend):

```bash
ONEAPI_DEVICE_SELECTOR=level_zero:gpu ./build/matmul
```

Run on CPU (OpenCL CPU runtime):

```bash
ONEAPI_DEVICE_SELECTOR=opencl:cpu ./build/matmul
```

Inspect detected devices and backends:

```bash
sycl-ls
```
