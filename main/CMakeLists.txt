idf_component_register(SRCS "app_main.cpp" 
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES wpa_supplicant wifi_connect
                    REQUIRES esp_wifi esp_event esp_netif nvs_flash)
