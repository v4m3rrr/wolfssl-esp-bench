#include "freertos/idf_additions.h"
#include "sdkconfig.h" // IWYU pragma: keep once
#include <FreeRTOS.h>
#include <esp_log.h>

#include <wolfssl/wolfcrypt/settings.h>

#include "benchmark.h"
#include "main.h"

#define BENCH_TIMEOUT_MS 60000

static TaskHandle_t bench_handle = NULL;
static int has_failed;
extern void measure_end();

#define define_run_func(func, ...)                                             \
  void run_##func##__VA_ARGS__(void *args) {                                   \
    TaskHandle_t parent = (TaskHandle_t)args;                                  \
    func(__VA_ARGS__);                                                         \
    xTaskNotifyGive(parent);                                                   \
    vTaskSuspend(NULL);                                                        \
  }

#define run_task(func, ...)                                                    \
  do {                                                                         \
    run_task_sec(run_##func##__VA_ARGS__);                                     \
    if (has_failed) {                                                          \
      return;                                                                  \
    }                                                                          \
  } while (0)

#if !defined(TUNE_NO_SIGN) && !defined(TUNE_NO_SIGN)
#define RUN_TASK_SIGN(func, ...) run_task(func##_sign, __VA_ARGS__)
#define RUN_TASK_VERIFY(func, ...) run_task(func##_verify, __VA_ARGS__)
#elif !defined(TUNE_NO_SIGN)
#define RUN_TASK_SIGN(func, ...) run_task(func##_sign, __VA_ARGS__)
#define RUN_TASK_VERIFY(func, ...)                                             \
  do {                                                                         \
  } while (0)
#elif !defined(TUNE_NO_VERIFY)
#define RUN_TASK_SIGN(func, ...)                                               \
  do {                                                                         \
  } while (0)
#define RUN_TASK_VERIFY(func, ...) run_task(func##_verify, __VA_ARGS__)
#endif

void run_task_sec(TaskFunction_t func) {
  xTaskCreatePinnedToCore(func, "bench", 32 * 1024,
                          (void *)xTaskGetCurrentTaskHandle(), 5, &bench_handle,
                          1);
  has_failed = !ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(BENCH_TIMEOUT_MS));
  vTaskDelete(bench_handle);
  if (has_failed)
    measure_end();
  vTaskDelay(pdMS_TO_TICKS(20));
}

#if !defined(TUNE_NO_SIGN) && !defined(TUNE_NO_SIGN)
#define DEFINE_RUN_FUNC_SIGN(func, arg) define_run_func(func##_sign, arg)
#define DEFINE_RUN_FUNC_VERIFY(func, arg) define_run_func(func##_verify, arg)
#elif !defined(TUNE_NO_SIGN)
#define DEFINE_RUN_FUNC_SIGN(func, arg) define_run_func(func##_sign, arg)
#define DEFINE_RUN_FUNC_VERIFY(func, arg)
#elif !defined(TUNE_NO_VERIFY)
#define DEFINE_RUN_FUNC_SIGN(func, arg)
#define DEFINE_RUN_FUNC_VERIFY(func, arg) define_run_func(func##_verify, arg)
#endif

#ifdef HAVE_FALCON
#ifndef WOLFSSL_NO_FALCON_LEVEL1
DEFINE_RUN_FUNC_SIGN(bench_falcon, 1)
DEFINE_RUN_FUNC_VERIFY(bench_falcon, 1)
#endif

#ifndef WOLFSSL_NO_FALCON_LEVEL5
DEFINE_RUN_FUNC_SIGN(bench_falcon, 5)
DEFINE_RUN_FUNC_VERIFY(bench_falcon, 5)
#endif
#endif

#ifdef WOLFSSL_HAVE_MLDSA
#ifndef WOLFSSL_NO_ML_DSA_44
DEFINE_RUN_FUNC_SIGN(bench_mldsa, 2);
DEFINE_RUN_FUNC_VERIFY(bench_mldsa, 2);
#endif
#ifndef WOLFSSL_NO_ML_DSA_65
DEFINE_RUN_FUNC_SIGN(bench_mldsa, 3);
DEFINE_RUN_FUNC_VERIFY(bench_mldsa, 3);
#endif
#ifndef WOLFSSL_NO_ML_DSA_87
DEFINE_RUN_FUNC_SIGN(bench_mldsa, 5);
DEFINE_RUN_FUNC_VERIFY(bench_mldsa, 5);
#endif
#endif

#ifdef WOLFSSL_HAVE_SLHDSA
#if !defined(TUNE_NO_VERIFY) && !defined(TUNE_NO_SIGN)
#define RUN_SLH_DSA(level)                                                     \
  do {                                                                         \
    run_task(bench_slhdsa_sign, level);                                        \
    run_task(bench_slhdsa_verify, level);                                      \
  } while (0)
#elif !defined(TUNE_NO_SIGN)
#define RUN_SLH_DSA(level)                                                     \
  do {                                                                         \
    run_task(bench_slhdsa_sign, level);                                        \
  } while (0)
#elif !defined(TUNE_NO_VERIFY)
#define RUN_SLH_DSA(level)                                                     \
  do {                                                                         \
    run_task(bench_slhdsa_verify, level);                                      \
  } while (0)
#endif

#define SLH_DSA_SHAKE_DEFINE(size, type)                                       \
  (!defined(WOLFSSL_SLHDSA_NO_SHAKE) &&                                        \
   !defined(WOLFSSL_SLHDSA_PARAM_NO_##size) &&                                 \
   !defined(WOLFSSL_SLHDSA_PARAM_NO_##type))

#define SLH_DSA_SHA2_DEFINE(size, type)                                        \
  (!defined(WOLFSSL_SLHDSA_NO_SHA2) &&                                         \
   !defined(WOLFSSL_SLHDSA_PARAM_NO_SHA2_##size) &&                            \
   !defined(WOLFSSL_SLHDSA_PARAM_NO_##type))

#if SLH_DSA_SHAKE_DEFINE(128, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 0);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 0);
#endif
#if SLH_DSA_SHAKE_DEFINE(128, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 1);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 1);
#endif
#if SLH_DSA_SHAKE_DEFINE(192, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 2);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 2);
#endif
#if SLH_DSA_SHAKE_DEFINE(192, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 3);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 3);
#endif
#if SLH_DSA_SHAKE_DEFINE(256, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 4);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 4);
#endif
#if SLH_DSA_SHAKE_DEFINE(256, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 5);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 5);
#endif

#if SLH_DSA_SHA2_DEFINE(128, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 6);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 6);
#endif
#if SLH_DSA_SHA2_DEFINE(128, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 7);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 7);
#endif
#if SLH_DSA_SHA2_DEFINE(192, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 8);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 8);
#endif
#if SLH_DSA_SHA2_DEFINE(192, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 9);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 9);
#endif
#if SLH_DSA_SHA2_DEFINE(256, SMALL)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 10);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 10);
#endif
#if SLH_DSA_SHA2_DEFINE(256, FAST)
DEFINE_RUN_FUNC_SIGN(bench_slhdsa, 11);
DEFINE_RUN_FUNC_VERIFY(bench_slhdsa, 11);
#endif
#endif

#ifdef WOLFSSL_HAVE_MLKEM
#ifndef WOLFSSL_NO_ML_KEM_512
#ifndef TUNE_NO_SIGN
define_run_func(bench_mlkem_encap, 0);
#endif
#ifndef TUNE_NO_VERIFY
define_run_func(bench_mlkem_decap, 0);
#endif
#endif
#ifndef WOLFSSL_NO_ML_KEM_768
#ifndef TUNE_NO_SIGN
define_run_func(bench_mlkem_encap, 1);
#endif
#ifndef TUNE_NO_VERIFY
define_run_func(bench_mlkem_decap, 1);
#endif
#endif
#ifndef WOLFSSL_NO_ML_KEM_1024
#ifndef TUNE_NO_SIGN
define_run_func(bench_mlkem_encap, 2);
#endif
#ifndef TUNE_NO_VERIFY
define_run_func(bench_mlkem_decap, 2);
#endif
#endif
#endif

#ifdef HAVE_FALCON
void run_falcons() {
#ifndef WOLFSSL_NO_FALCON_LEVEL1
  RUN_TASK_SIGN(bench_falcon, 1);
  RUN_TASK_VERIFY(bench_falcon, 1);
#endif

#ifndef WOLFSSL_NO_FALCON_LEVEL5
  RUN_TASK_SIGN(bench_falcon, 5);
  RUN_TASK_VERIFY(bench_falcon, 5);
#endif
}
#endif

#ifdef WOLFSSL_HAVE_MLDSA
void run_mldsas() {
#ifndef WOLFSSL_NO_ML_DSA_44
  RUN_TASK_SIGN(bench_mldsa, 2);
  RUN_TASK_VERIFY(bench_mldsa, 2);
#endif

#ifndef WOLFSSL_NO_ML_DSA_65
  RUN_TASK_SIGN(bench_mldsa, 3);
  RUN_TASK_VERIFY(bench_mldsa, 3);
#endif

#ifndef WOLFSSL_NO_ML_DSA_87
  RUN_TASK_SIGN(bench_mldsa, 5);
  RUN_TASK_VERIFY(bench_mldsa, 5);
#endif
}
#endif

#ifdef WOLFSSL_HAVE_MLKEM
void run_mlkems() {
#ifndef WOLFSSL_NO_ML_KEM_512
#ifndef TUNE_NO_SIGN
  run_task(bench_mlkem_encap, 0);
#endif
#ifndef TUNE_NO_VERIFY
  run_task(bench_mlkem_decap, 0);
#endif
#endif

#ifndef WOLFSSL_NO_ML_KEM_768
#ifndef TUNE_NO_SIGN
  run_task(bench_mlkem_encap, 1);
#endif
#ifndef TUNE_NO_VERIFY
  run_task(bench_mlkem_decap, 1);
#endif
#endif

#ifndef WOLFSSL_NO_ML_KEM_1024
#ifndef TUNE_NO_SIGN
  run_task(bench_mlkem_encap, 2);
#endif
#ifndef TUNE_NO_VERIFY
  run_task(bench_mlkem_decap, 2);
#endif
#endif
}
#endif

#ifdef WOLFSSL_HAVE_SLHDSA

void run_slhdsas() {
#if SLH_DSA_SHAKE_DEFINE(128, SMALL)
  RUN_SLH_DSA(0);
#endif
#if SLH_DSA_SHAKE_DEFINE(128, FAST)
  RUN_SLH_DSA(1);
#endif
#if SLH_DSA_SHAKE_DEFINE(192, SMALL)
  RUN_SLH_DSA(2);
#endif
#if SLH_DSA_SHAKE_DEFINE(192, FAST)
  RUN_SLH_DSA(3);
#endif
#if SLH_DSA_SHAKE_DEFINE(256, SMALL)
  RUN_SLH_DSA(4);
#endif
#if SLH_DSA_SHAKE_DEFINE(256, FAST)
  RUN_SLH_DSA(5);
#endif
#if SLH_DSA_SHA2_DEFINE(128, SMALL)
  RUN_SLH_DSA(6);
#endif
#if SLH_DSA_SHA2_DEFINE(128, FAST)
  RUN_SLH_DSA(7);
#endif
#if SLH_DSA_SHA2_DEFINE(192, SMALL)
  RUN_SLH_DSA(8);
#endif
#if SLH_DSA_SHA2_DEFINE(192, FAST)
  RUN_SLH_DSA(9);
#endif
#if SLH_DSA_SHA2_DEFINE(256, SMALL)
  RUN_SLH_DSA(10);
#endif
#if SLH_DSA_SHA2_DEFINE(256, FAST)
  RUN_SLH_DSA(11);
#endif
}
#endif

void app_main(void) {
  bench_init();

#ifdef HAVE_FALCON
  run_falcons();
#endif

#ifdef WOLFSSL_HAVE_MLDSA
  run_mldsas();
#endif

#ifdef WOLFSSL_HAVE_MLKEM
  run_mlkems();
#endif

#ifdef WOLFSSL_HAVE_SLHDSA
  run_slhdsas();
#endif

  bench_free();
  printf("END MAIN\n");
}
