#!/bin/bash
set -e

echo "======================================================="
echo " Building and Running Eigen Native Tests (Isolated)"
echo "======================================================="

# --- PRE-FLIGHT CHECKS ---
if ! command -v qemu-aarch64 &> /dev/null; then
    echo "ERROR: 'qemu-aarch64' command not found. Please install QEMU."
    exit 1
fi

# 1. Source the Yocto Toolchain Environment
export TARGET_BOARD="evm_aen" 
export YOCTO_SDK_PATH="/usr/local/tda4x_yocto_sdk_10.1.0"
export AARCH64="aarch64-oe"
export YOCTO_SYSROOT="${YOCTO_SDK_PATH}/sysroots/${AARCH64}-linux"

if [ ! -d "${YOCTO_SDK_PATH}" ]; then
    echo "ERROR: Yocto SDK directory not found."
    exit 1
fi

echo "INFO: Unsetting LD_LIBRARY_PATH to protect Yocto environment"
unset LD_LIBRARY_PATH

echo "INFO: Sourcing Yocto SDK from ${YOCTO_SDK_PATH}"
source ${YOCTO_SDK_PATH}/environment-setup-${AARCH64}-linux

export QEMU_LD_PREFIX=${YOCTO_SYSROOT}

# 3. Create an isolated build directory INSIDE eigen-3.4.0
BUILD_DIR="build_isolated_tests"
echo "INFO: Clearing old CMake cache..."
rm -rf $BUILD_DIR
mkdir -p $BUILD_DIR
cd $BUILD_DIR

# 4. Configure Eigen via CMake
# We enable testing, and tell it to route via QEMU
echo "INFO: Configuring CMake..."
cmake .. \
    -DBUILD_TESTING=ON \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_CROSSCOMPILING_EMULATOR="qemu-aarch64;-L;${YOCTO_SYSROOT}"

# 5. Compile select test executables
# We are building 'basicstuff_1' (general logic) and 'packetmath_1' 
# (which specifically verifies ARM Cortex-A53 NEON SIMD vectorization)
echo "INFO: Compiling core tests (basicstuff_1 and packetmath_1)..."
make basicstuff_1 packetmath_1 -j$(nproc)

# 6. Run the tests via QEMU
echo "INFO: Running basicstuff_1 via QEMU..."
qemu-aarch64 -L ${YOCTO_SYSROOT} ./test/basicstuff_1
echo "  -> basicstuff_1 passed! (Eigen is silent on success)"

echo "INFO: Running packetmath_1 (NEON SIMD validation) via QEMU..."
qemu-aarch64 -L ${YOCTO_SYSROOT} ./test/packetmath_1
echo "  -> packetmath_1 passed! (NEON optimizations are working)"

echo "======================================================="
echo " Eigen Isolated Tests Completed Successfully!"
echo "======================================================="
