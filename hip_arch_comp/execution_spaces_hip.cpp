#include <algorithm>
#include <cstdio>
#include <hip/hip_runtime.h>
#include <thrust/execution_policy.h>
#include <thrust/transform.h>
#include <thrust/universal_vector.h>
#include <vector>

auto main() -> int {
  float k = 0.5;
  float ambient_temp = 20;
  thrust::universal_vector<float> temp = {42, 24, 50};
  auto transformation = [=](float temp) __host__ __device__ {
    return temp + k * (ambient_temp - temp);
  };
  printf("step -> temp[0] | temp[1] | temp[2]\n");
  for (int step{}; step < 3; step++) {
    thrust::transform(thrust::device, temp.begin(), temp.end(), temp.begin(),
                      transformation);
    printf("%d -> %.2f | %.2f | %.2f\n", step, temp[0], temp[1], temp[2]);
  }
  return 0;
}
