#include <stdint.h>
#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

pcf8574_response_t pcf8574_set_pin_mode(uint8_t pin, uint8_t mode){
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (pin > 63 || (mode != pcf8574_INPUT && mode != pcf8574_OUTPUT)){
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    uint8_t address = pin / 8; // Convert pin index to address index for arrays
    pin = pin % 8; // Get the pin index within the module

    /*
     * We know that PCF8574 has 8 pins P0 - P7
     * 
     * But if we have more than 1 PCF8574 module we can 
     * make pin of the next module act as P8 - P15 and so on. 
     * So we can use pin index from 1 to 64
     * 
     * 0x20 = pin 0 - 7
     * 0x21 = pin 8 - 15
     * 0x22 = pin 16 - 23
     * and so on
     * 
     */

    pcf8574_pin_arr_temp = pcf8574_pin_arr[address];

    if(mode == pcf8574_INPUT){
        pcf8574_pin_arr_temp |= (1 << (pin));
    } else {
        pcf8574_pin_arr_temp &= ~(1 << (pin));
    }

    esp_err_t pcf8574_transmit_data = i2c_master_transmit(pcf8574_handler[address], &pcf8574_pin_arr_temp, 1, 1000);
    
    if (pcf8574_transmit_data != ESP_OK){


        response_value.status = pcf8574_transmit_data;
        return response_value;
    }

    pcf8574_pin_arr[address] = pcf8574_pin_arr_temp;

    if (mode == pcf8574_INPUT){
        pcf8574_pin_mode_arr[address] |= (1 << (pin));
    } else {
        pcf8574_pin_mode_arr[address] &= ~(1 << (pin));
    }

    response_value.status = ESP_OK;
    return response_value;
}