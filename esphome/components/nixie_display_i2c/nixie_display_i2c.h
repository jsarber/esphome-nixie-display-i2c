#pragma once

#include "const.h"
#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "esphome/components/i2c/i2c.h"

namespace esphome {
namespace nixie_display_i2c {

class NixieDisplayI2C : public PollingComponent, public i2c::I2CDevice {
 public:
  NixieDisplayI2C() = default;

  void setup() override {
    // Mark dirty on first setup to send initial state
    this->dirty_ = true;
    ESP_LOGE("nixie_display_i2c", "SETUP ENTERED");
    // Try to communicate with device to verify it's present
    uint8_t test_cmd[2] = {REG_DISPLAY_MODE, 0x00};
    auto err = this->write(test_cmd, 2);
    if (err != i2c::ERROR_OK) {
      ESP_LOGE("nixie_display_i2c", "Failed to communicate with device at address 0x%02X, error: %d", this->get_i2c_address(), err);
      this->status_set_warning();
      return;
    }
    ESP_LOGCONFIG("nixie_display_i2c", "Device found at address 0x%02X", this->get_i2c_address());
  }

  void update() override {
    if (this->is_failed()) {
      // Try to recover every 10 update cycles
      if (++recovery_counter_ >= 10) {
        recovery_counter_ = 0;
        ESP_LOGI("nixie_display_i2c", "Attempting to recover failed device...");

        uint8_t test_cmd[2] = {REG_DISPLAY_MODE, 0x00};
        auto err = this->write(test_cmd, 2);
        if (err == i2c::ERROR_OK) {
          ESP_LOGI("nixie_display_i2c", "Device recovered!");
          this->status_clear_error();
          consecutive_failures_ = 0;
          this->dirty_ = true;  // Resend state after recovery
        }
      }
      return;
    }

    if (this->dirty_) {
      if (send_state()) {
        this->dirty_ = false;
        consecutive_failures_ = 0;
        this->status_clear_warning();
      } else {
        consecutive_failures_++;
        if (consecutive_failures_ >= MAX_CONSECUTIVE_FAILURES) {
          ESP_LOGE("nixie_display_i2c", "Device stopped responding after %d failures, marking unavailable", consecutive_failures_);
          this->status_set_warning();
        }
      }
    }
  }

  void set_number(uint8_t number) {
    if (number > 9) number = 9;
    if (this->number_ != number) {
      this->number_ = number;
      this->dirty_ = true;
    }
  }

  void set_brightness(uint8_t brightness) {
    if (brightness < 25) brightness = 25;
    if (brightness > 255) brightness = 255;
    if (this->brightness_ != brightness) {
      this->brightness_ = brightness;
      this->dirty_ = true;
    }
  }

  void set_fade_in(bool fade_in) {
    if (this->fade_in_ != fade_in) {
      this->fade_in_ = fade_in;
      this->dirty_ = true;
    }
  }

  void set_fade_out(bool fade_out) {
    if (this->fade_out_ != fade_out) {
      this->fade_out_ = fade_out;
      this->dirty_ = true;
    }
  }

  void set_display_on(bool display_on) {
    if (this->display_on_ != display_on) {
      this->display_on_ = display_on;
      this->dirty_ = true;
    }
  }

 protected:
  static constexpr uint8_t MAX_CONSECUTIVE_FAILURES = 5;

  uint8_t number_{0};
  uint8_t brightness_{255};
  bool fade_in_{false};
  bool fade_out_{false};
  bool display_on_{true};
  bool dirty_{false};
  uint8_t consecutive_failures_{0};
  uint8_t recovery_counter_{0};

  bool send_state() {
    // Send display digit
    uint8_t digit_cmd[2] = {REG_DISPLAY_DIGIT, number_};
    auto err = this->write(digit_cmd, 2);
    if (err != i2c::ERROR_OK) {
      ESP_LOGW("nixie_display_i2c", "I2C write failed for DIGIT register: %d", err);
      return false;
    }

    // Send brightness
    uint8_t brightness_cmd[2] = {REG_DISPLAY_BRIGHTNESS, brightness_};
    err = this->write(brightness_cmd, 2);
    if (err != i2c::ERROR_OK) {
      ESP_LOGW("nixie_display_i2c", "I2C write failed for BRIGHTNESS register: %d", err);
      return false;
    }

    // Send display mode
    uint8_t mode = 0;
    if (display_on_) mode |= DISPLAY_ON;
    if (fade_in_) mode |= EFFECT_FADE_IN;
    if (fade_out_) mode |= EFFECT_FADE_OUT;
    uint8_t mode_cmd[2] = {REG_DISPLAY_MODE, mode};
    err = this->write(mode_cmd, 2);
    if (err != i2c::ERROR_OK) {
      ESP_LOGW("nixie_display_i2c", "I2C write failed for MODE register: %d", err);
      return false;
    }

    return true;
  }

//   void draw(display::DisplayBuffer &buffer) {
//     // Nothing to draw; hardware handles display.
//   }
};

}  // namespace nixie_display_i2c
}  // namespace esphome