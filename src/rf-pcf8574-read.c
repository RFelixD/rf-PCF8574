#include <stdint.h>

#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

pcf8574_response_t pcf8574_read_module(uint8_t address)
{
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (address < 0x20 || address > 0x27) {
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    address = address - 0x20;
    if (pcf8574_handler[address] == NULL) {
        response_value.status = ESP_ERR_INVALID_STATE;
        return response_value;
    }

    esp_err_t read_status = i2c_master_receive(
        pcf8574_handler[address],
        &pcf8574_pin_arr[address],
        sizeof(pcf8574_pin_arr[address]),
        1000);
    response_value.status = read_status;
    if (read_status == ESP_OK) {
        response_value.read_result = pcf8574_pin_arr[address];
    }
    return response_value;
}

pcf8574_response_t pcf8574_read(uint8_t pin)
{
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (pin > 63) {
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    uint8_t module = pin / 8;
    if (pcf8574_handler[module] == NULL) {
        response_value.status = ESP_ERR_INVALID_STATE;
        return response_value;
    }

    uint8_t port_state;
    response_value.status = i2c_master_receive(
        pcf8574_handler[module],
        &port_state,
        sizeof(port_state),
        1000);
    if (response_value.status == ESP_OK) {
        response_value.read_result = (uint8_t)((port_state >> (pin % 8)) & 1U);
    }

    return response_value;
}
