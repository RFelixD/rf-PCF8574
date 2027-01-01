#include <stdint.h>
#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

pcf8574_response_t pcf8574_set_module_mode(uint8_t address, uint8_t binary_mode){
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    if (address < 0x20 || address > 0x27){
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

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

    address -= 0x20; // Convert address to index for arrays
    

    pcf8574_pin_arr_temp = pcf8574_pin_arr[address] | binary_mode;

    esp_err_t pcf8574_transmit_data = i2c_master_transmit(pcf8574_handler[address], &pcf8574_pin_arr_temp, 1, 1000);
    if (pcf8574_transmit_data != ESP_OK){
        response_value.status = pcf8574_transmit_data;
        return response_value;
    }
    
    pcf8574_pin_arr[address] = pcf8574_pin_arr_temp;

    pcf8574_pin_mode_arr[address] &= 0x00;
    pcf8574_pin_mode_arr[address] |= binary_mode;
    
    response_value.status = ESP_OK;
    return response_value;
}