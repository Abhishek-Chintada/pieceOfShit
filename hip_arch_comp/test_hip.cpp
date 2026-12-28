#include "hip/hip_runtime.h"
#include <hip/hip_runtime.h>
#include <iostream>
#include <vector>

__global__ void vec_add(const float *a, const float *b, float *c, int n) {
  int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) {
    c[i] = a[i] + b[i];
  }
}

int main() {
  int n = 1024;
  size_t bytes = n * sizeof(float);

  std::vector<float> h_a(n, 1.5f), h_b(n, 2.5f), h_c(n, 0.0f);
  float *d_a, *d_b, *d_c;

  hipMalloc(&d_a, bytes);
  hipMalloc(&d_b, bytes);
  hipMalloc(&d_c, bytes);

  hipMemcpy(d_a, h_a.data(), bytes, hipMemcpyHostToDevice);
  hipMemcpy(d_b, h_b.data(), bytes, hipMemcpyHostToDevice);

  int threads = 256;
  int blocks = (n + threads - 1) / threads;
  vec_add<<<blocks, threads>>>(d_a, d_b, d_c, n);
  hipDeviceSynchronize();

  hipMemcpy(h_c.data(), d_c, bytes, hipMemcpyDeviceToHost);

  std::cout << "c[0] = " << h_c[0] << ", c[n-1] = " << h_c[n - 1] << "\n";

  hipFree(d_a);
  hipFree(d_b);
  hipFree(d_c);
  return 0;
}
