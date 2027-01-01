#include <stdint.h>
#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

pcf8574_response_t pcf8574_write(uint8_t pin, uint8_t value){
    pcf8574_response_t response_value;
    if (pin > 63 || (value != pcf8574_LOW && value != pcf8574_HIGH)){
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }
    uint8_t address = pin / 8; // Convert pin index to address index for arrays
    pin = pin % 8; // Get the pin index within the module

    if (pcf8574_pin_mode_arr[address] & (1 << pin)) {
        response_value.status = ESP_ERR_NOT_ALLOWED;
        return response_value;
    }

    if (value == pcf8574_HIGH) {
        pcf8574_pin_arr_temp = pcf8574_pin_arr[address] | (1 << pin);
    } else {
        pcf8574_pin_arr_temp = pcf8574_pin_arr[address] & ~(1 << pin);
    }

    if ((pcf8574_output_active_high_arr[address] & (1 << pin)) != (1 << pin)){
        pcf8574_pin_arr_temp ^= (1 << pin);
    }

    esp_err_t pcf8574_transmit_data = i2c_master_transmit(pcf8574_handler[address], &pcf8574_pin_arr_temp, 1, 1000);
    if (pcf8574_transmit_data != ESP_OK){
        response_value.status = pcf8574_transmit_data;
        return response_value;
    }
    
    pcf8574_pin_arr[address] = pcf8574_pin_arr_temp;
    
    response_value.status = ESP_OK;
    return response_value;
}