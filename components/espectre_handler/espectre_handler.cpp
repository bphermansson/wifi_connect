#include "espectre_handler.h"
#include "espectre_services_sdk.h"

#include <esp_log.h>

namespace {
constexpr const char *TAG = "espectre.example";

bool log_enabled(void *, espectre::LogLevel level, const char *tag) {
  return static_cast<esp_log_level_t>(level) <= esp_log_level_get(tag);
}

void log_write(void *, espectre::LogLevel level, const char *tag, int,
               const char *format, va_list args) {
  esp_log_va(ESP_LOG_CONFIG_INIT(static_cast<esp_log_level_t>(level) | ESP_LOG_CONFIGS_DEFAULT),
             tag, format, args);
}

class MotionListener : public espectre::IRuntimeListener {
 public:
  void on_motion_state_changed(const espectre::RuntimeSnapshot &snapshot) override {
    if (snapshot.ready_to_publish && snapshot.motion_state == espectre::MotionState::MOTION) {
      ESP_LOGI(TAG, "Motion detected");
    }
  }
  void on_runtime_fault(const char *message) override { ESP_LOGE(TAG, "Runtime: %s", message); }
};

MotionListener listener;
espectre::RuntimeFrontendController runtime;
}  // namespace

void espectre_init(void) {
  esp_log_level_set("*", ESP_LOG_WARN);
  esp_log_level_set(TAG, ESP_LOG_INFO);
  if (!espectre::set_log_sink({nullptr, log_enabled, log_write})) {
    ESP_LOGE(TAG, "Unable to register SDK logging");
  }
  ESP_ERROR_CHECK(espectre::nvs_init_with_erase_fallback());
}

bool espectre_setup(void) {
  const auto sensing = espectre::make_runtime_sensing_config_from_kconfig();
  if (!runtime.set_config(sensing) || !runtime.setup(&listener)) {
    ESP_LOGE(TAG, "Unable to initialize sensing");
    return false;
  }
  return true;
}

void espectre_loop(void) {
  runtime.loop();
}
