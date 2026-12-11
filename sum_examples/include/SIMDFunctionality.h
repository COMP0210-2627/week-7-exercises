#pragma once

#include <cstddef>

#if defined(__AVX__)
    #define USE_AVX 1
    #define USE_X64_NOAVX 0
    #define USE_ARM 0
 
#elif defined(__SSE__)
    #define USE_AVX 0
    #define USE_X64_NOAVX 1
    #define USE_ARM 0
 
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
    #define USE_AVX 0
    #define USE_X64_NOAVX 0
    #define USE_ARM 1
 
#else
    #error "No supported SIMD instruction set is available."
#endif

#if USE_X64_NOAVX
#include <xmmintrin.h>
#endif

#if USE_AVX
#include <immintrin.h>
#endif


#if USE_ARM
#include <arm_neon.h>
#endif

//x86 with AVX
#if USE_AVX
    const std::size_t W = 8;
    using VEC = __m256;
    inline VEC SET_ZERO() { return _mm256_setzero_ps(); }
    inline VEC ADD(VEC a, VEC b) { return _mm256_add_ps(a, b); }
    inline VEC SUB(VEC a, VEC b) { return _mm256_sub_ps(a, b); }
    inline VEC LOAD(const float *p) { return _mm256_load_ps(p); }
    inline void STORE(float* p, VEC a) { return _mm256_store_ps(p, a); }
#endif 

//x86 without AVX
#if USE_X64_NOAVX
    const std::size_t W = 4;
    using VEC = __m128;
    inline VEC SET_ZERO() { return _mm_setzero_ps(); }
    inline VEC ADD(VEC a, VEC b) { return _mm_add_ps(a, b); }
    inline VEC SUB(VEC a, VEC b) { return _mm_sub_ps(a, b); }
    inline VEC LOAD(const float *p) { return _mm_load_ps(p); }
    inline void STORE(float* p, VEC a) { return _mm_store_ps(p, a); }
#endif

//ARM
#if USE_ARM
    const std::size_t W = 4;
    using VEC = float32x4_t;
    inline VEC SET_ZERO() { return vdupq_n_f32(0); }
    inline VEC ADD(VEC a, VEC b) { return vaddq_f32(a, b); }
    inline VEC SUB(VEC a, VEC b) { return vsubq_f32(a, b); }
    inline VEC LOAD(const float *p) { return vld1q_f32(p); }
    inline void STORE(float* p, VEC a) { return vst1q_f32(p, a); }
#endif

