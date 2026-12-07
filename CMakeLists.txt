cmake_minimum_required(VERSION 3.16)

# No task watchdog resets during long benchmarks
add_compile_definitions(WOLFSSL_ESP_NO_WATCHDOG=1)

#set(EXCLUDE_COMPONENTS
#    lwip esp_netif esp_netif_stack esp_wifi wpa_supplicant esp_coex esp_phy
#    bt esp_hid openthread ieee802154 esp_hal_ieee802154
#    esp_http_client esp_https_ota esp_eth mqtt tcp_transport esp-tls
#    protocomm wifi_provisioning esp_local_ctrl esp_http_server esp_https_server
#    esp_lcd cmock unity
#)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# ESP-IDF 6+: avoid "dangerous relocation: call8 ... memcpy" errors.
# Both ESP32 and ESP32-S3 are Xtensa, so no per-target check is needed.
if(IDF_VERSION_MAJOR GREATER_EQUAL 6)
    idf_build_set_property(COMPILE_OPTIONS "-mlongcalls" APPEND)
endif()

project(wolfssl_benchmark)
