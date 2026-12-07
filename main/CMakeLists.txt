set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DWOLFSSL_USER_SETTINGS")

idf_component_register(
    SRCS        
            main.c 
            benchmark.c 
            bench_falcon.c 
            bench_keys.c 
            bench_mldsa.c 
            bench_slhdsa.c 
            bench_mlkem.c
    INCLUDE_DIRS "." "./include"
    PRIV_REQUIRES driver esp_timer wolfssl
)

