#include <wolfssl/wolfcrypt/settings.h>

#include "bench_keys.h"
#include "benchmark.h"
#include <wolfssl/wolfcrypt/wc_mldsa.h>

#ifdef WOLFSSL_HAVE_MLDSA

static const char tag[] = "bench_mldsa";

static int init(wc_MlDsaKey *key, int level) {
  int ret = 0;

  g_bench_data.ops = "warmup";

  ret = wc_MlDsaKey_Init(key, 0, 0);
  if (ret != 0) {
    ESP_LOGE(tag, "wc_MlDsaKey_Init failed %d\n", ret);
    return -1;
  }

  if (ret == 0) {
    ret = wc_MlDsaKey_SetParams(key, level);
    if (ret != 0) {
      ESP_LOGE(tag, "wc_MlDsaKey_SetParams failed %d\n", ret);
      return -1;
    }
  }

#ifndef WOLFSSL_NO_ML_DSA_44
  if (level == 2)
    g_bench_data.algorithm = "ML-DSA-44";
#endif
#ifndef WOLFSSL_NO_ML_DSA_65
  if (level == 3)
    g_bench_data.algorithm = "ML-DSA-65";
#endif
#ifndef WOLFSSL_NO_ML_DSA_87
  if (level == 5)
    g_bench_data.algorithm = "ML-DSA-87";
#endif
  if (ret != 0) {
    printf("Failed to load private key\n");
    return -1;
  }
#if defined(WOLFSSL_NO_ML_DSA_44) && defined(WOLFSSL_NO_ML_DSA_65) &&          \
    defined(WOLFSSL_NO_ML_DSA_87)
  ret = -1;
  printf("WOLFSSL macros level failure;code =%d\n", ret);
  return ret;
#endif

  return 0;
}

int bench_mldsa_sign(int level) {
  int ret = 0;
  int i = 0;
  wc_MlDsaKey key;
  byte sig[MLDSA_MAX_SIG_SIZE];
  word32 sig_sz;

  ret = init(&key, level);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 10;
#ifndef WOLFSSL_NO_ML_DSA_44
  if (level == 2)
    ret = wc_MlDsaKey_ImportPrivRaw(&key, mldsa44_priv, mldsa44_priv_len);
#endif
#ifndef WOLFSSL_NO_ML_DSA_65
  if (level == 3)
    ret = wc_MlDsaKey_ImportPrivRaw(&key, mldsa65_priv, mldsa65_priv_len);
#endif
#ifndef WOLFSSL_NO_ML_DSA_87
  if (level == 5)
    ret = wc_MlDsaKey_ImportPrivRaw(&key, mldsa87_priv, mldsa87_priv_len);
#endif
  if (ret != 0) {
    printf("Failed to load private key\n");
    return -1;
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up
  for (i = 0; i < 2; i++) {
    sig_sz = MLDSA_MAX_SIG_SIZE;
    ret = wc_MlDsaKey_SignCtx(&key, NULL, 0, sig, &sig_sz, test_msg,
                              test_msg_len, &g_rng);
    if (ret != 0) {
      printf("wc_MlDsaKey_SignCtx failed;code =%d\n", ret);
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "sign";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      sig_sz = MLDSA_MAX_SIG_SIZE;
      ret = wc_MlDsaKey_SignCtx(&key, NULL, 0, sig, &sig_sz, test_msg,
                                test_msg_len, &g_rng);
      if (ret != 0) {
        printf("wc_MlDsaKey_SignCtx failed;code =%d\n", ret);
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_MlDsaKey_Free(&key);
  return ret;
}

int bench_mldsa_verify(int level) {
  int ret = 0;
  int i = 0;
  wc_MlDsaKey key;
  const byte *sig;
  word32 sig_sz = 0;

  int verify = 0;

  ret = init(&key, level);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 10;

#ifndef WOLFSSL_NO_ML_DSA_44
  if (level == 2) {
    ret = wc_MlDsaKey_ImportPubRaw(&key, mldsa44_pub, mldsa44_pub_len);
    sig = mldsa44_sig;
    sig_sz = mldsa44_sig_len;
  }
#endif

#ifndef WOLFSSL_NO_ML_DSA_65
  if (level == 3) {
    ret = wc_MlDsaKey_ImportPubRaw(&key, mldsa65_pub, mldsa65_pub_len);
    sig = mldsa65_sig;
    sig_sz = mldsa65_sig_len;
  }
#endif
#ifndef WOLFSSL_NO_ML_DSA_87
  if (level == 5) {
    ret = wc_MlDsaKey_ImportPubRaw(&key, mldsa87_pub, mldsa87_pub_len);
    sig = mldsa87_sig;
    sig_sz = mldsa87_sig_len;
  }
#endif
  if (ret != 0) {
    printf("Failed to load public key\n");
    return -1;
  }

  measure_memory_start(&g_bench_data);
  // Just run to warm up
  for (i = 0; i < 10; i++) {
    ret = wc_MlDsaKey_VerifyCtx(&key, sig, sig_sz, NULL, 0, test_msg,
                                test_msg_len, &verify);
    if (ret != 0 || verify != 1) {
      printf("wc_MlDsaKey_VerifyCtx failed %d, verify %d\n", ret, verify);
      ret = -1;
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "verify";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      ret = wc_MlDsaKey_VerifyCtx(&key, sig, sig_sz, NULL, 0, test_msg,
                                  test_msg_len, &verify);
      if (ret != 0 || verify != 1) {
        printf("wc_MlDsaKey_VerifyCtx failed %d, verify %d\n", ret, verify);
        ret = -1;
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_MlDsaKey_Free(&key);
  return ret;
}
#endif // WOLFSSL_HAVE_MLDSA
