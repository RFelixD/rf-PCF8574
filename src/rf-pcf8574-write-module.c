#include <stdint.h>
#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

pcf8574_response_t pcf8574_write_module(uint8_t address, uint8_t binary_output){
    pcf8574_response_t response_value;
     if (address < 0x20 || address > 0x27){
        response_value.status = ESP_ERR_INVALID_ARG;
        return response_value;
    }

    address -= 0x20; // Convert address to index for arrays

    /*
     * For example
     * 
     * pin mode 1 = input
     * pin mode 0 = output
     * 
     * pin_mode_arr[0] =    1110 1011
     * pin_arr[0]      =    111x 1x11
     * binary          =    0000 1111
     * 
     * we can't directly change pin arr to binary because we need to check 
     * the pin mode first, if the pin mode is input we can't change the 
     * pin arr to binary
     * 
     * So how do we check it?
     * pin mode 1 restrict pin arr only to 1
     * pin mode 0 allow pin arr to be 0 or 1
     * 
     * we can use ANL (&) operator
     * 
     * for example
     * 
     * pin_mode_arr[0] =    1110 1011
     * binary          =    0000 1111
     * --------------------------------- (ANL)
     * result          =    0000 1011
     * 
     * if result equal to pin_mode_arr[0] then we can change pin_arr[0] to binary
     * but if not we need to return ESP_ERR_NOT_ALLOWED because we can't 
     * change some pin_arr[0] to binary
     */

     if ((pcf8574_pin_mode_arr[address] & binary_output) != pcf8574_pin_mode_arr[address]){
        response_value.status = ESP_ERR_NOT_ALLOWED;
        return response_value;
     }

    /*
     * pin_mode_arr[0] =    1010 0011
     * pin_arr[0]      =    1x1x xx11
     * binary          =    1110 1011
     * 
     * pin_mode_arr[0] =    1010 0011
     * binary          =    1110 1011
     * --------------------------------- (ANL)
     * result          =    1010 0011
     * 
     * because result is equal to pin_mode_arr[0] then we can change pin_arr[0] to binary
     * 
     * but wait some pin_arr[0] is output active low, so we need to change the binary to active low first
     * 
     * pin_output_active_high_arr[0]
     * 0 = active low
     * 1 = active high
     * 
     * pin_mode_arr[0]               =    1010 0011
     * pin_arr[0]                    =    1x1x xx11
     * pin_output_active_high_arr[0] =    1001 1001
     * binary                        =    1110 1011
     * 
     * first we need to know which pin is act as output
     * ~pin_mode_arr[0]              =    0101 1100
     * ~pin_output_active_high_arr[0]=    0110 0110
     * ------------------------------------------------(ANDL)
     * result                        =    0100 0100
     * 
     * wait remember demorgan law, we can use it A' AND B' = A NOR B
     * 
     * pin_mode_arr[0]               =    1010 0011
     * pin_output_active_high_arr[0] =    1001 1001
     * ------------------------------------------------(ORL)
     * result                        =    1011 1011
     * ~result                       =    0100 0100
     * 
     * then we know that pin 3 and 6 are active low, so what's next
     * 
     * ~result                      =    0100 0100
     * binary                       =    1110 1011
     * ------------------------------------------------(XORL)
     * result                       =    1010 1111
     * 
     * delete pin_arr[0] first to 0x00 because we need to change all pin_arr[0] to binary
     * then we can change pin_arr[0] to binary
     * 
     */

    pcf8574_pin_arr_temp = (~(pcf8574_pin_mode_arr[address] | pcf8574_output_active_high_arr[address]) ^ binary_output);

    esp_err_t pcf8574_transmit_data = i2c_master_transmit(pcf8574_handler[address], &pcf8574_pin_arr_temp, 1, 1000);
    if (pcf8574_transmit_data != ESP_OK){
        response_value.status = pcf8574_transmit_data;
        return response_value;
    }
    
    pcf8574_pin_arr[address] = pcf8574_pin_arr_temp;

    response_value.status = ESP_OK;
    return response_value;
}