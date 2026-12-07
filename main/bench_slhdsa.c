#include <wolfssl/wolfcrypt/settings.h>

#include "bench_keys.h"
#include "benchmark.h"
#include <wolfssl/wolfcrypt/wc_slhdsa.h>

#ifdef WOLFSSL_HAVE_SLHDSA

static const char tag[] = "bench_slhdsa";
static char slhdsa_name[32];

#define SETTER_HELPER(name)                                                    \
  do {                                                                         \
    if (sk != NULL)                                                            \
      *sk = slhdsa_##name##_priv;                                              \
    if (sk_sz != NULL)                                                         \
      *sk_sz = slhdsa_##name##_priv_len;                                       \
    if (pk != NULL)                                                            \
      *pk = slhdsa_##name##_pub;                                               \
    if (pk_sz != NULL)                                                         \
      *pk_sz = slhdsa_##name##_pub_len;                                        \
    if (sig != NULL)                                                           \
      *sig = slhdsa_##name##_sig;                                              \
    if (sig_sz != NULL)                                                        \
      *sig_sz = slhdsa_##name##_sig_len;                                       \
  } while (0)
static void set_data(int param, const byte **sk, word32 *sk_sz, const byte **pk,
                     word32 *pk_sz, const byte **sig, word32 *sig_sz) {
  switch (param) {
  case SLHDSA_SHAKE128S:
    SETTER_HELPER(shake_128S);
    break;
  case SLHDSA_SHAKE128F:
    SETTER_HELPER(shake_128F);
    break;
  case SLHDSA_SHAKE192S:
    SETTER_HELPER(shake_192S);
    break;
  case SLHDSA_SHAKE192F:
    SETTER_HELPER(shake_192F);
    break;
  case SLHDSA_SHAKE256S:
    SETTER_HELPER(shake_256S);
    break;
  case SLHDSA_SHAKE256F:
    SETTER_HELPER(shake_256F);
    break;
#ifndef WOLFSSL_SLHDSA_NO_SHA2
  case SLHDSA_SHA2_128S:
    SETTER_HELPER(sha2_128S);
    break;
  case SLHDSA_SHA2_128F:
    SETTER_HELPER(sha2_128F);
    break;
  case SLHDSA_SHA2_192S:
    SETTER_HELPER(sha2_192S);
    break;
  case SLHDSA_SHA2_192F:
    SETTER_HELPER(sha2_192F);
    break;
  case SLHDSA_SHA2_256S:
    SETTER_HELPER(sha2_256S);
    break;
  case SLHDSA_SHA2_256F:
    SETTER_HELPER(sha2_256F);
    break;
#endif
  }
}

static int init(SlhDsaKey *key, int param) {
  int ret = 0;
  int len;

  ret = wc_SlhDsaKey_Init(key, param, 0, 0);
  if (ret != 0) {
    ESP_LOGE(tag, "SlhDsaKey_Init failed %d\n", ret);
    return -1;
  }
  len = wc_SlhDsaKey_PublicSize(key) / 2 * 8;
  if (SLHDSA_IS_SHA2((enum SlhDsaParam)param)) {
    XMEMCPY(slhdsa_name, "SLH-DSA-SHA2-", 14);
    snprintf(slhdsa_name + 13, sizeof(slhdsa_name) - 13, "%d%c", len,
             (param & 1) ? 'F' : 'S');
  } else {
    /* SHAKE family: include the SHAKE token explicitly so output rows
     * are symmetric with the SHA2 branch (e.g. "SLH-DSA-SHAKE-S" /
     * "SLH-DSA-SHAKE-F" rather than the previous "SLH-DSA-S"). */
    XMEMCPY(slhdsa_name, "SLH-DSA-SHAKE-", 15);
    snprintf(slhdsa_name + 14, sizeof(slhdsa_name) - 14, "%d%c", len,
             (param & 1) ? 'F' : 'S');
  }
  g_bench_data.algorithm = slhdsa_name;
  g_bench_data.ops = "warmup";
  g_bench_data.scaler = 10;

  return 0;
}

int bench_slhdsa_sign(int param) {
  int ret = 0;
  int i = 0;
  SlhDsaKey key;
  byte sig[WC_SLHDSA_MAX_SIG_LEN];
  word32 sig_sz = 0;
  const byte *sk = NULL;
  unsigned int sk_sz = 0;

  ret = init(&key, param);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 1;

  set_data(param, &sk, &sk_sz, NULL, NULL, NULL, NULL);
  ret = wc_SlhDsaKey_ImportPrivate(&key, sk, sk_sz);
  if (ret != 0) {
    printf("wc_SlhDsaKey_ImportPrivate failed;code =%d\n", ret);
    return ret;
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up that enough for this
  // for (i = 0; i < 1; i++) {
  //  sig_sz = WC_SLHDSA_MAX_SIG_LEN;
  //  ret = wc_SlhDsaKey_Sign(&key, NULL, 0, test_msg, test_msg_len, sig,
  //                          &sig_sz, &g_rng);
  //  if (ret != 0) {
  //    printf("wc_SlhDsaKey_Sign failed;code =%d\n", ret);
  //    measure_memory_end(&g_bench_data);
  //    return ret;
  //  }
  //}
  g_bench_data.ops = "sign";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      sig_sz = WC_SLHDSA_MAX_SIG_LEN;
      ret = wc_SlhDsaKey_Sign(&key, NULL, 0, test_msg, test_msg_len, sig,
                              &sig_sz, &g_rng);
      if (ret != 0) {
        printf("wc_SlhDsaKey_Sign failed;code =%d\n", ret);
        goto error;
      }
    }

  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_SlhDsaKey_Free(&key);
  return ret;
}

int bench_slhdsa_verify(int param) {
  int ret = 0;
  int i = 0;
  SlhDsaKey key;
  const byte *pk = NULL;
  word32 pk_sz = 0;
  const byte *sig = NULL;
  word32 sig_sz = 0;

  ret = init(&key, param);
  if (ret != 0) {
    printf("init failed;code =%d\n", ret);
    return ret;
  }

  g_bench_data.scaler = 10;

  set_data(param, NULL, NULL, &pk, &pk_sz, &sig, &sig_sz);
  ret = wc_SlhDsaKey_ImportPublic(&key, pk, pk_sz);
  if (ret != 0) {
    printf("wc_SlhDsaKey_ImportPublic failed;code =%d\n", ret);
    return ret;
  }

  measure_memory_start(&g_bench_data);
  // Just run to warm up
  for (i = 0; i < 1; i++) {
    ret =
        wc_SlhDsaKey_Verify(&key, NULL, 0, test_msg, test_msg_len, sig, sig_sz);
    if (ret != 0) {
      printf("wc_SlhDsaKey_Verify failed %d\n", ret);
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "verify";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      ret = wc_SlhDsaKey_Verify(&key, NULL, 0, test_msg, test_msg_len, sig,
                                sig_sz);
      if (ret != 0) {
        printf("wc_SlhDsaKey_Verify failed %d\n", ret);
        measure_memory_end(&g_bench_data);
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);
  wc_SlhDsaKey_Free(&key);

  return ret;
}
#endif // WOLFSSL_HAVE_SLHDSA
