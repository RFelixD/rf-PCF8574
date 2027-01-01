#include <stdint.h>

#include "rf-PCF8574.h"

static pcf8574_response_t set_pin_polarity(uint8_t pin, uint8_t active_high)
{
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (pin > 63) {
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    uint8_t module = pin / 8;
    uint8_t bit_mask = (uint8_t)(1U << (pin % 8));
    if (active_high) {
        pcf8574_output_active_high_arr[module] |= bit_mask;
    } else {
        pcf8574_output_active_high_arr[module] &= (uint8_t)~bit_mask;
    }

    response_value.status = ESP_OK;
    return response_value;
}

static pcf8574_response_t set_module_polarity(uint8_t address, uint8_t active_high)
{
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (address < 0x20 || address > 0x27) {
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    address = address - 0x20;
    pcf8574_output_active_high_arr[address] = active_high ? 0xFF : 0x00;

    response_value.status = ESP_OK;
    return response_value;
}

pcf8574_response_t pcf8574_active_high(uint8_t pin)
{
    return set_pin_polarity(pin, 1);
}

pcf8574_response_t pcf8574_active_high_module(uint8_t address)
{
    return set_module_polarity(address, 1);
}

pcf8574_response_t pcf8574_active_low(uint8_t pin)
{
    return set_pin_polarity(pin, 0);
}

pcf8574_response_t pcf8574_active_low_module(uint8_t address)
{
    return set_module_polarity(address, 0);
}
