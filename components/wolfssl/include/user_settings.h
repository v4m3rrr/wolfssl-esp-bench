/* user_settings.h
 *
 * Algorithms enabled (everything else is off):
 *   ML-DSA, ML-KEM, SLH-DSA, Falcon
 *
 * Layout:
 *   1. Build switches  - flip these to compare builds
 *   2. Platform
 *   3. Algorithms      - what is compiled in
 *   4. TUNING          - EVERY memory / code-size / speed flag lives here
 *
 */

#include "sdkconfig.h"

#define NO_CRYPT_BENCHMARK
#define WOLFSSL_XTENSA_FAST_UNSAFE
// #define WOLFSSL_HW_METRICS
#define NO_INTERNAL_AND_PRE
#define WOLFSSL_SMALL_STACK /* stack buffers go to the heap      */

/* ========================================================================== */
/* 1. BUILD SWITCHES                                                          */
/* ========================================================================== */
/* #define TUNE_NORMAL_CODE */
/* #define TUNE_SMALL_CODE */
/* #define TUNE_MILD_CODE */
#define TUNE_NORMAL_RAM
/* #define TUNE_SMALL_RAM */
/* #define TUNE_SMALLEST_RAM */
/* #define TUNE_SIGN_AND_VERIFY */
#define TUNE_NO_SIGN
/* #define TUNE_NO_VERIFY */
/* #define TUNE_MLDSA_2 */
/* #define TUNE_MLDSA_3 */
/* #define TUNE_MLDSA_5 */
/* #define TUNE_MLDSA_NO_SMALL_MEM_POLY64 */
/* #define TUNE_MLDSA_SMALL_MEM_POLY64 */
/* #define TUNE_MLKEM_1 */
/* #define TUNE_MLKEM_3 */
/* #define TUNE_MLKEM_5 */
#define TUNE_FALCON_1
/* #define TUNE_FALCON_5 */
/* #define TUNE_SLHDSA_SHA2 */
/* #define TUNE_SLHDSA_SHAKE */
/* #define TUNE_SLHDSA_128 */
/* #define TUNE_SLHDSA_192 */
/* #define TUNE_SLHDSA_256 */
/* #define TUNE_SLHDSA_FAST */
/* #define TUNE_SLHDSA_SMALL */
// runs
// */

#if defined(TUNE_SLHDSA_SHA2) && defined(TUNE_SLHDSA_SHAKE)
#error "Pick only one of TUNE_SLHDSA_SHA2 / TUNE_SLHDSA_SHAKE"
#endif
#if defined(TUNE_SLHDSA_SMALL) && defined(TUNE_SLHDSA_FAST)
#error "Pick only one of SMALL / FAST"
#endif
#if defined(TUNE_SMALL_RAM) && defined(TUNE_SMALLEST_RAM)
#error "Pick only one RAM level"
#endif
#if defined(TUNE_SMALL_CODE) && defined(TUNE_MILD_CODE)
#error "Pick only one CODE level"
#endif

/* ========================================================================== */
/* 2. PLATFORM                                                                */
/* ========================================================================== */
#undef WOLFSSL_ESPIDF
#define WOLFSSL_ESPIDF
#define WOLFSSL_ESP32
#define WOLFCRYPT_ONLY /* no TLS, no SSL layer                     */
#define SINGLE_THREADED
#define NO_FILESYSTEM
#define WOLFSSL_ESP_NO_WATCHDOG 1 /* long benchmark loops trip the watchdog */

#if !defined(CONFIG_IDF_TARGET_ESP32)
#warning "Trimmed for classic ESP32; check HW-accel and RSA settings below"
#endif

/* ---- Everything not needed ---- */
#define NO_DES3
#define NO_MD5
#define NO_SHA
#define NO_DH
#define NO_DSA
#define NO_PWDBASED
#define NO_SESSION_CACHE
#define NO_RSA
#define NO_ECC
#define NO_ECDSA
#define NO_ECDH
#define NO_ECDHE

#define NO_AES
#define NO_MD4
#define NO_HMAC
#define NO_KDF
#define NO_CODING
#define NO_ERROR_STRINGS
#define BENCH_EMBEDDED

#define WOLFCRYPT_ONLY /* drops the whole TLS layer, the biggest win if not    \
                          already on */
#define NO_FILESYSTEM
#define NO_WRITEV
#define NO_DEV_RANDOM /* if you use the ESP hardware RNG */
#define NO_CERTS      /* only if you don't parse certificates */
#define NO_SIG_WRAPPER
#define NO_OLD_TLS
#define NO_PSK
#define NO_RC4
#define NO_MAIN_DRIVER

#define NO_SHA512 /* only if no SLH-DSA SHA2-192/256 */
#define NO_SHA384

/* ========================================================================== */
/* 3. ALGORITHMS                                                              */
/* ========================================================================== */

#if defined(TUNE_SLHDSA_SHA2)
#define WOLFSSL_SHA512 /* SLH-DSA */
#define WOLFSSL_SHA3
#define WOLFSSL_SHAKE256
#undef NO_HMAC

#define WOLFSSL_SLHDSA_NO_SHAKE
#define WOLFSSL_HAVE_SLHDSA
#define WOLFSSL_SLHDSA_SHA2

#if defined(TUNE_SLHDSA_128)
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_256
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_192
#endif

#if defined(TUNE_SLHDSA_192)
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_256
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_128
#endif

#if defined(TUNE_SLHDSA_256)
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_192
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_128
#endif

#endif

#if defined(TUNE_SLHDSA_SHAKE)
#define WOLFSSL_SHA3
#define WOLFSSL_SHAKE256

#define WOLFSSL_SLHDSA_NO_SHA2

#define WOLFSSL_HAVE_SLHDSA
#define WOLFSSL_SLHDSA_SHAKE

#if defined(TUNE_SLHDSA_128)
#define WOLFSSL_SLHDSA_PARAM_NO_192
#define WOLFSSL_SLHDSA_PARAM_NO_256
#endif

#if defined(TUNE_SLHDSA_192)
#define WOLFSSL_SLHDSA_PARAM_NO_256
#define WOLFSSL_SLHDSA_PARAM_NO_128
#endif

#if defined(TUNE_SLHDSA_256)
#define WOLFSSL_SLHDSA_PARAM_NO_192
#define WOLFSSL_SLHDSA_PARAM_NO_128
#endif

#endif

#if defined(TUNE_SLHDSA_SMALL)
#define WOLFSSL_SLHDSA_PARAM_NO_FAST
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_FAST
#endif

#if defined(TUNE_SLHDSA_FAST)
#define WOLFSSL_SLHDSA_PARAM_NO_SMALL
#define WOLFSSL_SLHDSA_PARAM_NO_SHA2_SMALL
#endif

#if defined(TUNE_MLDSA_2)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mldsa

#define WOLFSSL_HAVE_MLDSA
#define WOLFSSL_NO_ML_DSA_65
#define WOLFSSL_NO_ML_DSA_87
#endif

#if defined(TUNE_MLDSA_3)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mldsa
#define WOLFSSL_HAVE_MLDSA
#define WOLFSSL_NO_ML_DSA_44
#define WOLFSSL_NO_ML_DSA_87
#endif

#if defined(TUNE_MLDSA_5)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mldsa
#define WOLFSSL_HAVE_MLDSA
#define WOLFSSL_NO_ML_DSA_44
#define WOLFSSL_NO_ML_DSA_65
#endif

#if defined(TUNE_MLKEM_1)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mlkem
#define WOLFSSL_HAVE_MLKEM
#define WOLFSSL_NO_ML_KEM_768
#define WOLFSSL_NO_ML_KEM_1024
#endif

#if defined(TUNE_MLKEM_3)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mlkem
#define WOLFSSL_HAVE_MLKEM
#define WOLFSSL_NO_ML_KEM_512
#define WOLFSSL_NO_ML_KEM_1024
#endif

#if defined(TUNE_MLKEM_5)
#define WOLFSSL_SHA3     // this needs shake
#define WOLFSSL_SHAKE128 // this needs mldsa
#define WOLFSSL_SHAKE256 // this needs mlkem
#define WOLFSSL_HAVE_MLKEM
#define WOLFSSL_NO_ML_KEM_512
#define WOLFSSL_NO_ML_KEM_768
#endif

#if defined(TUNE_FALCON_1)
#define WOLFSSL_SHA3     // this needs shake256
#define WOLFSSL_SHAKE256 // this needs faclon

#define WOLFSSL_EXPERIMENTAL_SETTINGS
#define HAVE_FALCON
#define WOLFSSL_NO_FALCON_LEVEL5
#endif

#if defined(TUNE_FALCON_5)
#define WOLFSSL_SHA3     // this needs shake256
#define WOLFSSL_SHAKE256 // this needs faclon
#define WOLFSSL_EXPERIMENTAL_SETTINGS
#define HAVE_FALCON
#define WOLFSSL_NO_FALCON_LEVEL1
#endif

/* ========================================================================== */
/* 4. TUNING - all memory / code-size / speed flags                           */
/* ========================================================================== */

/* ---- 4a. Flash / code size (TUNE_SMALL_CODE) ---- */
#ifdef TUNE_SMALL_CODE
#ifdef WOLFSSL_HAVE_MLKEM
#define WOLFSSL_MLKEM_SMALL
#endif

#ifdef WOLFSSL_HAVE_MLDSA
#define WOLFSSL_MLDSA_SMALL
#endif

#define WOLFSSL_MLDSA_NO_ASN1 /* no DER import/export of ML-DSA keys */
#define WOLFSSL_MLKEM_NO_ASN1 /* no DER import/export of ML-KEM keys */
#endif                        // TUNE_SMALL_CODE

#ifdef TUNE_MILD_CODE
#ifdef WOLFSSL_HAVE_MLKEM
#define WOLFSSL_MLKEM_NO_LARGE_CODE
#endif

#ifdef WOLFSSL_HAVE_MLDSA
#define WOLFSSL_MLDSA_NO_LARGE_CODE
#endif

#define WOLFSSL_MLDSA_NO_ASN1 /* no DER import/export of ML-DSA keys */
#define WOLFSSL_MLKEM_NO_ASN1 /* no DER import/export of ML-KEM keys */
#endif                        // TUNE_MILD_CODE

/* ---- 4b. RAM (TUNE_SMALL_RAM) ---- */
#ifdef TUNE_SMALL_RAM
#ifdef WOLFSSL_HAVE_MLKEM
/* ML-KEM: one polynomial at a time, small speed cost, C code only */
#define WOLFSSL_MLKEM_MAKEKEY_SMALL_MEM
#define WOLFSSL_MLKEM_ENCAPSULATE_SMALL_MEM
#define WOLFSSL_MLKEM_DYNAMIC_KEYS
#endif

#ifdef WOLFSSL_HAVE_MLDSA
/* ML-DSA: streaming implementations, slower */
#define WOLFSSL_MLDSA_MAKE_KEY_SMALL_MEM
#define WOLFSSL_MLDSA_SIGN_SMALL_MEM
#define WOLFSSL_MLDSA_VERIFY_SMALL_MEM
#define WOLFSSL_MLDSA_DYNAMIC_KEYS /* right-sized key buffers on the heap */
/* Smaller still, slower again (use INSTEAD of the plain forms above):
 *   #define WOLFSSL_MLDSA_SIGN_SMALLEST_MEM
 *   #define WOLFSSL_MLDSA_VERIFY_SMALLEST_MEM
 * Middle ground for signing (value = rows of matrix A to precompute,
 * must be >= 1; PRECALC and PRECALC_A are mutually exclusive):
 *   #define WOLFSSL_MLDSA_SIGN_SMALL_MEM_PRECALC_A 1                    */

#ifdef TUNE_MLDSA_SMALL_MEM_POLY64
#define WOLFSSL_MLDSA_SMALL_MEM_POLY64
#endif
#endif

#ifdef HAVE_FALCON
/* Falcon: low-memory signer (avoids the ~120 KB ffLDL tree at Falcon-1024) */
#define WOLFSSL_FALCON_SIGN_SMALL_MEM
/* Smaller still:  #define WOLFSSL_FALCON_SIGN_SMALLEST_MEM */
#endif

#endif

#ifdef TUNE_SMALLEST_RAM

#ifdef WOLFSSL_HAVE_MLKEM
/* ML-KEM: one polynomial at a time, small speed cost, C code only */
#define WOLFSSL_MLKEM_MAKEKEY_SMALL_MEM
#define WOLFSSL_MLKEM_ENCAPSULATE_SMALL_MEM
#define WOLFSSL_MLKEM_DYNAMIC_KEYS
#endif
#ifdef WOLFSSL_HAVE_MLDSA
/* ML-DSA: streaming implementations, slower */
#define WOLFSSL_MLDSA_MAKE_KEY_SMALL_MEM
/* #define WOLFSSL_MLDSA_SIGN_SMALL_MEM */
/* #define WOLFSSL_MLDSA_VERIFY_SMALL_MEM */
#define WOLFSSL_MLDSA_DYNAMIC_KEYS /* right-sized key buffers on the heap */
/* Smaller still, slower again (use INSTEAD of the plain forms above):*/
#define WOLFSSL_MLDSA_SIGN_SMALLEST_MEM
#define WOLFSSL_MLDSA_VERIFY_SMALLEST_MEM
/* Middle ground for signing (value = rows of matrix A to precompute,
 * must be >= 1; PRECALC and PRECALC_A are mutually exclusive):
 *   #define WOLFSSL_MLDSA_SIGN_SMALL_MEM_PRECALC_A 1                    */
#endif
#ifdef HAVE_FALCON
/* Falcon: low-memory signer (avoids the ~120 KB ffLDL tree at Falcon-1024) */
/* #define WOLFSSL_FALCON_SIGN_SMALL_MEM */
#define WOLFSSL_FALCON_SIGN_SMALLEST_MEM
#endif

#endif
