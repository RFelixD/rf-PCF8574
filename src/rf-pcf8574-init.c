#include <stdint.h>
#include "driver/i2c_master.h"
#include "rf-pcf8574.h"
 
i2c_master_dev_handle_t  pcf8574_handler[8];
uint8_t pcf8574_pin_arr_temp = 0x00;
uint8_t pcf8574_pin_arr[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint8_t pcf8574_pin_mode_arr[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
uint8_t pcf8574_output_active_high_arr[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

pcf8574_response_t pcf8574_init(i2c_master_bus_handle_t master_handler) {
    pcf8574_response_t response_value;
    response_value.read_result = 0;

    uint8_t j = 0;

    if (master_handler == NULL){
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    for (uint8_t i = 0x20; i < 0x28; i++){
        i2c_device_config_t pcf8574_config = {
            .dev_addr_length = I2C_ADDR_BIT_7,
            .device_address = i,
            .scl_speed_hz = 100000
        }; 
        esp_err_t add_device_status = 
            i2c_master_bus_add_device(
                master_handler, 
                &pcf8574_config,
                &pcf8574_handler[j]);
        if (add_device_status != ESP_OK){
            response_value.status = add_device_status;
            return response_value;
        }
        j++;
    }
    response_value.status = ESP_OK;
    return response_value;
}