#include <wolfssl/wolfcrypt/settings.h>

#include "benchmark.h"
#include "freertos/idf_additions.h"
#include <wolfcrypt/falcon.h>
#include <wolfcrypt/wc_mldsa.h>
#include <wolfcrypt/wc_mlkem.h>
#include <wolfcrypt/wc_slhdsa.h>
#include <wolfssl/certs_test.h>

#include <esp_log.h>

#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>

#ifdef WOLFSSL_STATIC_MEMORY
static WOLFSSL_HEAP_HINT *HEAP_HINT;
#else
#define HEAP_HINT NULL
#endif

#ifndef BENCH_MIN_RUNTIME_SEC
#define BENCH_MIN_RUNTIME_SEC (double)1.0F
#endif

#define BENCH_TIMING_SCALER                                                    \
  100 // when call two timing check this assumes that for example 10
      // operation was made

struct bench_data_t volatile g_bench_data;

void measure_end() {
  measure_timing_end(&g_bench_data);
  measure_memory_end(&g_bench_data);
}

void measure_memory_start(struct bench_data_t volatile *data) {
#ifndef BENCH_MEASURE_HEAP_OFF
  heap_caps_monitor_local_minimum_free_size_start();
  data->heap_bytes = heap_caps_get_free_size(MALLOC_CAP_8BIT);
#endif
  data->stack_bytes = uxTaskGetStackHighWaterMark(NULL);
}
void measure_timing_start(struct bench_data_t volatile *data) {
  data->tries = 0;
  if (data->scaler == 0)
    data->scaler = BENCH_TIMING_SCALER;
  data->time_us = esp_timer_get_time();
}

void measure_memory_end(struct bench_data_t volatile *data) {
#ifndef BENCH_MEASURE_HEAP_OFF
  size_t min_free = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);
  heap_caps_monitor_local_minimum_free_size_stop();
#endif
#ifndef BENCH_MEASURE_HEAP_OFF
  if (data->heap_bytes != 0)
    data->heap_bytes = data->heap_bytes - min_free;
#endif
  if (data->stack_bytes != 0)
    data->stack_bytes = data->stack_bytes - uxTaskGetStackHighWaterMark(NULL);
  printf(
#ifndef BENCH_MEASURE_HEAP_OFF
      "%" PRIu32 "," // heap_peak_bytes
#endif
      "%" PRIu32 "\n", // stack_peak_bytes
#ifndef BENCH_MEASURE_HEAP_OFF
      data->heap_bytes,
#endif
      data->stack_bytes);
  data->heap_bytes = 0;
  data->stack_bytes = 0;
}
void measure_timing_end(struct bench_data_t volatile *data) {
  int64_t time = esp_timer_get_time();
  data->time_us = (time - data->time_us);
  if (data->tries != 0) {
    data->time_us /= data->tries;
    printf("%s,%s,%" PRId64 ",%" PRId32 ",", data->algorithm, data->ops,
           data->time_us, data->tries);

    data->tries = 0;
  } else {
    printf("%s,%s,0,%" PRId32 ",", data->algorithm, data->ops, data->tries);
  }
}

WC_RNG g_rng;

int bench_init(void) {
  int ret = 0;
  if ((ret = wolfCrypt_Init()) != 0) {
    return -1;
  }

  if ((ret = wc_InitRng(&g_rng)) < 0) {
    return -1;
  }

  g_bench_data.algorithm = "Not defined";
  g_bench_data.ops = "Not defined";
  printf("algorithm,ops,avg_time_us,tries,heap_peak_bytes,stack_peak_bytes\n");

  return 0;
}

int bench_free(void) {
  int ret = 0;
  wc_FreeRng(&g_rng);
  if ((ret = wolfCrypt_Cleanup()) != 0) {
    return -1;
  }
  printf("Benchmark complete\n");
  return 0;
}
