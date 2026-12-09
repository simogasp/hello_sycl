#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>

#include <sycl/sycl.hpp>

constexpr float EPSILON = 1e-3F;

int main()
{
    // Matrix size: N x N (1024x1024 = ~1 million elements, ~2 billion ops)
    // Increase N to 2048 or 4096 if your GPU finishes too quickly!
    constexpr size_t mat_size{1024};

    // 1. Select the default device (CPU or GPU depending on runtime/compile flags)
    sycl::queue q{sycl::default_selector_v};

    std::cout << "Running on device: " << q.get_device().get_info<sycl::info::device::name>() << "\n";
    std::cout << "Device type: " << (q.get_device().is_gpu() ? "GPU" : "CPU") << "\n";
    std::cout << "Matrix size: " << mat_size << " x " << mat_size << "\n\n";

    // 2. Allocate Unified Shared Memory (USM) accessible by host and device
    auto* A = sycl::malloc_shared<float>(mat_size * mat_size, q);
    auto* B = sycl::malloc_shared<float>(mat_size * mat_size, q);
    auto* C = sycl::malloc_shared<float>(mat_size * mat_size, q);

    // Initialize matrices
    for(size_t i = 0; i < mat_size * mat_size; ++i)
    {
        A[i] = 1.0F;
        B[i] = 2.0F;
        C[i] = 0.0F;
    }

    // 3. Warm-up run (compiles/JITs the kernel so startup overhead isn't measured)
    q.parallel_for(sycl::range<2>{mat_size, mat_size},
                   [=](sycl::id<2> idx) {
                       const size_t row = idx[0];
                       const size_t col = idx[1];
                       float sum = 0.0F;
                       for(size_t k = 0; k < mat_size; ++k)
                       {
                           sum += A[row * mat_size + k] * B[k * mat_size + col];
                       }
                       C[row * mat_size + col] = sum;
                   })
      .wait();

    // 4. Timed benchmark run
    auto start = std::chrono::high_resolution_clock::now();

    q.parallel_for(sycl::range<2>{mat_size, mat_size},
                   [=](sycl::id<2> idx) {
                       const size_t row = idx[0];
                       const size_t col = idx[1];
                       float sum = 0.0F;
                       for(size_t k = 0; k < mat_size; ++k)
                       {
                           sum += A[row * mat_size + k] * B[k * mat_size + col];
                       }
                       C[row * mat_size + col] = sum;
                   })
      .wait(); // .wait() is critical: SYCL kernels are asynchronous!

    const auto end = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double, std::milli> elapsed = end - start;

    // 5. Verify result (1.0 * 2.0 summed N times should equal 2.0 * N)
    const float expected = 2.0F * mat_size;
    const bool ok = std::abs(C[0] - expected) < EPSILON && std::abs(C[mat_size * mat_size - 1] - expected) < EPSILON;

    // Calculate GFLOPS (2 * N^3 operations)
    const double gflops = (2.0 * mat_size * mat_size * mat_size) / (elapsed.count() * 1e6);

    std::cout << "Verification: " << (ok ? "PASSED" : "FAILED") << "\n";
    std::cout << "Execution time: " << elapsed.count() << " ms\n";
    std::cout << "Performance: " << gflops << " GFLOPS\n";

    // 6. Free USM memory
    sycl::free(A, q);
    sycl::free(B, q);
    sycl::free(C, q);

    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
