#include <wolfssl/wolfcrypt/settings.h>

#include "bench_keys.h"
#include "benchmark.h"
#include <wolfssl/wolfcrypt/wc_mlkem.h>

#ifdef WOLFSSL_HAVE_MLKEM

static const char tag[] = "bench_mlkem";

static int init(MlKemKey *key, int level) {
  int ret = 0;

  g_bench_data.ops = "warmup";

  switch (level) {
#ifndef WOLFSSL_NO_ML_KEM
#ifdef WOLFSSL_WC_ML_KEM_512
  case WC_ML_KEM_512:
    g_bench_data.algorithm = "ML-KEM-512";
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_768
  case WC_ML_KEM_768:
    g_bench_data.algorithm = "ML-KEM-768";
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_1024
  case WC_ML_KEM_1024:
    g_bench_data.algorithm = "ML-KEM-1024";
    break;
#endif
#endif
  }

  ret = wc_MlKemKey_Init(key, level, 0, 0);
  if (ret != 0) {
    ESP_LOGE(tag, "wc_MlKemKey_Init failed %d\n", ret);
    return -1;
  }

  return 0;
}

int bench_mlkem_encap(int level) {
  int ret = 0;
  int i = 0;
  MlKemKey key;
  byte ct[WC_ML_KEM_MAX_CIPHER_TEXT_SIZE];
  byte ss[WC_ML_KEM_SS_SZ];

  ret = init(&key, level);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 10;

  switch (level) {
#ifndef WOLFSSL_NO_ML_KEM
#ifdef WOLFSSL_WC_ML_KEM_512
  case WC_ML_KEM_512:
    wc_MlKemKey_DecodePublicKey(&key, mlkem512_pub, mlkem512_pub_len);
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_768
  case WC_ML_KEM_768:
    wc_MlKemKey_DecodePublicKey(&key, mlkem768_pub, mlkem768_pub_len);
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_1024
  case WC_ML_KEM_1024:
    wc_MlKemKey_DecodePublicKey(&key, mlkem1024_pub, mlkem1024_pub_len);
    break;
#endif
#endif
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up
  for (i = 0; i < 10; i++) {
    ret = wc_MlKemKey_Encapsulate(&key, ct, ss, &g_rng);
    if (ret != 0) {
      printf("wc_MlKemKey_Encapsulate failed;code =%d\n", ret);
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }

  g_bench_data.ops = "encap";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      ret = wc_MlKemKey_Encapsulate(&key, ct, ss, &g_rng);
      if (ret != 0) {
        printf("wc_MlKemKey_Encapsulate failed;code =%d\n", ret);
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_MlKemKey_Free(&key);
  return ret;
}

int bench_mlkem_decap(int level) {
  int ret = 0;
  int i = 0;
  MlKemKey key;
  const byte *ct = NULL;
  word32 ct_sz = 0;
  byte ss[WC_ML_KEM_SS_SZ];

  ret = init(&key, level);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 10;

  switch (level) {
#ifndef WOLFSSL_NO_ML_KEM
#ifdef WOLFSSL_WC_ML_KEM_512
  case WC_ML_KEM_512:
    wc_MlKemKey_DecodePrivateKey(&key, mlkem512_priv, mlkem512_priv_len);
    ct = mlkem512_ct;
    ct_sz = mlkem512_ct_len;
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_768
  case WC_ML_KEM_768:
    wc_MlKemKey_DecodePrivateKey(&key, mlkem768_priv, mlkem768_priv_len);
    ct = mlkem768_ct;
    ct_sz = mlkem768_ct_len;
    break;
#endif
#ifdef WOLFSSL_WC_ML_KEM_1024
  case WC_ML_KEM_1024:
    wc_MlKemKey_DecodePrivateKey(&key, mlkem1024_priv, mlkem1024_priv_len);
    ct = mlkem1024_ct;
    ct_sz = mlkem1024_ct_len;
    break;
#endif
#endif
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up
  for (i = 0; i < 10; i++) {
    ret = wc_MlKemKey_Decapsulate(&key, ss, ct, ct_sz);
    if (ret != 0) {
      printf("wc_MlKemKey_Decapsulate failed %d\n", ret);
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "decap";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      ret = wc_MlKemKey_Decapsulate(&key, ss, ct, ct_sz);
      if (ret != 0) {
        printf("wc_MlKemKey_Decapsulate failed %d\n", ret);
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_MlKemKey_Free(&key);
  return ret;
}
#endif
