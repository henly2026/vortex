#include <vx_intrinsics.h>
#include "common.h"

// KMU off: avoid multi-lane patterns that stall this RTL config; one lane does all elements.
int main() {
  if (vx_warp_id() != 0 || vx_thread_id() != 0)
    return 0;

  kernel_arg_t* arg = (kernel_arg_t*)csr_read(VX_CSR_MSCRATCH);
  auto src0_ptr = reinterpret_cast<TYPE*>(arg->src0_addr);
  auto src1_ptr = reinterpret_cast<TYPE*>(arg->src1_addr);
  auto dst_ptr  = reinterpret_cast<TYPE*>(arg->dst_addr);

  for (uint32_t i = 0; i < arg->num_points; ++i) {
    dst_ptr[i] = src0_ptr[i] + src1_ptr[i];
  }
  return 0;
}
