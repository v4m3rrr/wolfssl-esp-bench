#ifndef BENCHMARK_H
#define BENCHMARK_H

// #define BENCH_MEASURE_HEAP_OFF 1
#include <esp_timer.h>

int bench_init(void);
int bench_free(void);

#ifdef HAVE_FALCON
int bench_falcon_sign(int level);
int bench_falcon_verify(int level);
#endif

#ifdef WOLFSSL_HAVE_MLDSA
int bench_mldsa_sign(int level);
int bench_mldsa_verify(int level);
#endif

#ifdef WOLFSSL_HAVE_SLHDSA
int bench_slhdsa_sign(int level);
int bench_slhdsa_verify(int level);
#endif

#ifdef WOLFSSL_HAVE_MLKEM
int bench_mlkem_encap(int level);
int bench_mlkem_decap(int level);
#endif

#define BENCH_TIMING_MIN_US 10000000 // 10 sec

struct bench_data_t {
  int64_t time_us;
#ifndef BENCH_MEASURE_HEAP_OFF
  uint32_t heap_bytes;
#endif
  uint32_t stack_bytes;
  int32_t tries;
  int32_t scaler;
  const char *algorithm;
  const char *ops;
};
extern struct bench_data_t volatile g_bench_data;

void measure_memory_start(struct bench_data_t volatile *data);
void measure_timing_start(struct bench_data_t volatile *data);
void measure_memory_end(struct bench_data_t volatile *data);
void measure_timing_end(struct bench_data_t volatile *data);
static inline __attribute__((always_inline)) int
measure_timing_check(struct bench_data_t volatile *data) {
  data->tries += data->scaler;
  return (BENCH_TIMING_MIN_US > (esp_timer_get_time() - data->time_us));
}

struct WC_RNG;
extern struct WC_RNG g_rng;

#endif // BENCHMARK_H
