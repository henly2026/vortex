// Workgroup launch on host (vx_start_wg). Uses KMU CTA CSRs for blockIdx / threadIdx / blockDim.
#include <vx_spawn.h>
#include "common.h"

int main() {
  kernel_arg_t* arg = (kernel_arg_t*)csr_read(VX_CSR_MSCRATCH);

  uint32_t bidx = blockIdx.x;
  uint32_t tidx = threadIdx.x;
  uint32_t bdim = blockDim.x;
  uint32_t globalId = bidx * bdim + tidx;

  auto src0_ptr = reinterpret_cast<TYPE*>(arg->src0_addr);
  auto src1_ptr = reinterpret_cast<TYPE*>(arg->src1_addr);
  auto dst_ptr  = reinterpret_cast<TYPE*>(arg->dst_addr);

  dst_ptr[globalId] = src0_ptr[globalId] + src1_ptr[globalId];

  return 0;
}
