#include <stdint.h>

#include "esp_log.h"
#include "rf-pcf8574.h"

static const char *TAG = "PCF8574";

pcf8574_response_t pcf8574_dump_module(uint8_t address)
{
    pcf8574_response_t response_value = pcf8574_read_module(address);
    if (response_value.status != ESP_OK) {
        return response_value;
    }

    uint8_t index = address - 0x20;
    uint8_t pin_states = pcf8574_pin_arr[index];
    ESP_LOGI(
        TAG,
        "Address 0x%02X: P0=%u P1=%u P2=%u P3=%u P4=%u P5=%u P6=%u P7=%u",
        address,
        (unsigned)((pin_states >> 0) & 1U),
        (unsigned)((pin_states >> 1) & 1U),
        (unsigned)((pin_states >> 2) & 1U),
        (unsigned)((pin_states >> 3) & 1U),
        (unsigned)((pin_states >> 4) & 1U),
        (unsigned)((pin_states >> 5) & 1U),
        (unsigned)((pin_states >> 6) & 1U),
        (unsigned)((pin_states >> 7) & 1U));

    return response_value;
}

pcf8574_response_t pcf8574_dump_all_modules(void)
{
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    for (uint8_t address = 0x20; address <= 0x27; address++) {
        response_value = pcf8574_dump_module(address);
    }

    response_value.status = ESP_OK;
    return response_value;
}
