#pragma once

#if defined(__CUDACC__)
#define GFX_HOST_DEVICE __host__ __device__
#else
#define GFX_HOST_DEVICE
#endif
