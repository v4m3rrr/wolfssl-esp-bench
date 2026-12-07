#include <wolfssl/wolfcrypt/settings.h>

#include "bench_keys.h"
#include "benchmark.h"
#include <wolfssl/wolfcrypt/falcon.h>

#ifdef HAVE_FALCON

static const char tag[] = "bench_falcon";

static int init(falcon_key *key, int level) {
  int ret = 0;

  g_bench_data.ops = "warmup";

  if (level == 1)
    g_bench_data.algorithm = "FALCON-1";
  else
    g_bench_data.algorithm = "FALCON-5";

  ret = wc_falcon_init(key);
  if (ret != 0) {
    ESP_LOGE(tag, "wc_falcon_init failed %d\n", ret);
    return -1;
  }

  ret = wc_falcon_set_level(key, level);
  if (ret != 0) {
    ESP_LOGE(tag, "wc_falcon_set_level failed %d\n", ret);
    return -1;
  }
  return 0;
}

int bench_falcon_sign(int level) {
  int ret = 0;
  int i = 0;

  byte sig[FALCON_MAX_SIG_SIZE];
  word32 sig_size = sizeof(sig);
  falcon_key key;

  ret = init(&key, level);
  if (ret != 0) {
    ESP_LOGE(tag, "init failed %d\n", ret);
    return -1;
  }
  g_bench_data.scaler = 10;

  if (ret == 0) {
    if (level == 1) {
      ret = wc_falcon_import_private_only(falcon1_priv, falcon1_priv_len, &key);
    } else {
      ret = wc_falcon_import_private_only(falcon5_priv, falcon5_priv_len, &key);
    }

    if (ret != 0) {
      ESP_LOGE(tag, "wc_falcon_import_private_only failed %d\n", ret);
      return -1;
    }
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up
  for (i = 0; i < g_bench_data.scaler; i++) {
    sig_size = sizeof(sig);
    ret = wc_falcon_sign_msg(test_msg, test_msg_len, sig, &sig_size, &key,
                             &g_rng);
    if (ret != 0) {
      printf("wc_falcon_sign_msg failed;code =%d\n", ret);
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "sign";

  measure_timing_start(&g_bench_data);
  do {

    for (i = 0; i < g_bench_data.scaler; i++) {
      sig_size = sizeof(sig);
      ret = wc_falcon_sign_msg(test_msg, test_msg_len, sig, &sig_size, &key,
                               &g_rng);
      if (ret != 0) {
        printf("wc_falcon_sign_msg failed;code =%d\n", ret);
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_falcon_free(&key);

  return ret;
}

int bench_falcon_verify(int level) {
  int ret = 0;
  int i = 0;
  falcon_key key;
  const byte *sig;
  word32 sig_sz;

  int verify = 0;

  ret = init(&key, level);
  if (ret != 0) {
    ESP_LOGE(tag, "init failed %d\n", ret);
    return -1;
  }

  g_bench_data.scaler = 100;

  if (ret == 0) {
    if (level == 1) {
      ret = wc_falcon_import_public(falcon1_pub, falcon1_pub_len, &key);
      sig = falcon1_sig;
      sig_sz = falcon1_sig_len;
    } else {
      ret = wc_falcon_import_public(falcon5_pub, falcon5_pub_len, &key);
      sig = falcon5_sig;
      sig_sz = falcon5_sig_len;
    }

    if (ret != 0) {
      ESP_LOGE(tag, "wc_falcon_import_private_only failed %d\n", ret);
      return -1;
    }
  }

  measure_memory_start(&g_bench_data);

  // Just run to warm up
  for (i = 0; i < g_bench_data.scaler; i++) {
    ret = wc_falcon_verify_msg(sig, sig_sz, test_msg, test_msg_len, &verify,
                               &key);
    if (ret != 0 || verify != 1) {
      printf("wc_falcon_verify_msg failed %d, verify %d\n", ret, verify);
      ret = -1;
      measure_memory_end(&g_bench_data);
      return ret;
    }
  }
  g_bench_data.ops = "verify";
  measure_timing_start(&g_bench_data);
  do {
    for (i = 0; i < g_bench_data.scaler; i++) {
      ret = wc_falcon_verify_msg(sig, sig_sz, test_msg, test_msg_len, &verify,
                                 &key);
      if (ret != 0 || verify != 1) {
        printf("wc_falcon_verify_msg failed %d, verify %d\n", ret, verify);
        ret = -1;
        goto error;
      }
    }
  } while (measure_timing_check(&g_bench_data));

error:
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);

  wc_falcon_free(&key);

  return ret;
}
#endif // HAVE_FALCON
