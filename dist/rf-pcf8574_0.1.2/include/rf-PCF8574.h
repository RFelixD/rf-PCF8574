/**
 * @file rf-PCF8574.h
 * @brief API for controlling PCF8574 I/O expanders over I2C.
 *
 * The driver supports up to eight 7-bit addresses, 0x20 through 0x27.
 * Pins use a global index from 0 to 63: each address maps to eight
 * consecutive pin indexes.
 */
#pragma once

#include <stdint.h>
#include "driver/i2c_master.h"
#include "esp_err.h"

/** Logic-low value for pin writes. */
#define pcf8574_LOW 0
/** Logic-high value for pin writes. */
#define pcf8574_HIGH 1

/** Set a pin as an input; represented by a 1 in a mode mask. */
#define pcf8574_INPUT 1
/** Set a pin as an output; represented by a 0 in a mode mask. */
#define pcf8574_OUTPUT 0

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Result of a PCF8574 driver operation.
 *
 * @note @c read_result is meaningful only for read operations. For a pin read
 *       it is 0 or 1; for a module read it contains the raw 8-bit port value.
 */
typedef struct {
    uint8_t read_result;
    esp_err_t status;
} pcf8574_response_t;

/**
 * @brief Scratch byte used to prepare a port value before an I2C transfer.
 *
 * This is driver state. Applications should not modify it directly.
 */
extern uint8_t pcf8574_pin_arr_temp;

/**
 * @brief Last cached physical port value for each module.
 *
 * Index 0 corresponds to address 0x20, index 7 to address 0x27.
 */
extern uint8_t pcf8574_pin_arr[8];

/**
 * @brief Software mode mask for each module.
 *
 * A set bit represents an input; a clear bit represents an output.
 */
extern uint8_t pcf8574_pin_mode_arr[8];

/**
 * @brief Output-polarity mask for each module.
 *
 * A set bit represents active-high output logic; a clear bit represents
 * active-low output logic.
 */
extern uint8_t pcf8574_output_active_high_arr[8];

/**
 * @brief I2C device handles indexed by address minus 0x20.
 */
extern i2c_master_dev_handle_t pcf8574_handler[8];

/**
 * @brief Register the PCF8574 address range on an initialized I2C master bus.
 *
 * Adds device handles for addresses 0x20 through 0x27. This registers the
 * addresses with the I2C driver; it does not probe whether a physical device
 * is present at each address.
 *
 * @param master_handler Handle to an initialized I2C master bus.
 * @return @c ESP_OK on success, otherwise the ESP-IDF error code in @c status.
 */
pcf8574_response_t pcf8574_init(i2c_master_bus_handle_t master_handler);

/**
 * @brief Configure one pin as input or output.
 *
 * The selected pin is written to the port: input sets its latch bit high,
 * output clears its latch bit low.
 *
 * @param pin Global pin index in the range 0-63.
 * @param mode @ref pcf8574_INPUT or @ref pcf8574_OUTPUT.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_set_pin_mode(uint8_t pin, uint8_t mode);

/**
 * @brief Configure all eight pins of one module using a mode bit mask.
 *
 * Each set bit in @p binary_mode configures that pin as input; each clear bit
 * configures it as output. For example, @c 0x0F sets P0-P3 as inputs and
 * P4-P7 as outputs. Existing output latch values are retained, while input
 * latch bits are set high.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @param binary_mode 8-bit mode mask; 1 means input and 0 means output.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_set_module_mode(uint8_t address, uint8_t binary_mode);

/**
 * @brief Write a logic value to one output pin.
 *
 * Active-high or active-low output polarity is applied before transmission.
 *
 * @param pin Global pin index in the range 0-63.
 * @param value @ref pcf8574_LOW or @ref pcf8574_HIGH.
 * @return Operation status in @c status. Returns @c ESP_ERR_NOT_ALLOWED if
 *         the pin is configured as an input.
 */
pcf8574_response_t pcf8574_write(uint8_t pin, uint8_t value);

/**
 * @brief Write logical output values to one module.
 *
 * Bits configured as inputs must be set to 1 in @p binary_output. Output
 * bits are converted according to their active-high/active-low polarity.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @param binary_output 8-bit logical output value.
 * @return Operation status in @c status. Returns @c ESP_ERR_NOT_ALLOWED if
 *         an input bit is set to 0.
 */
pcf8574_response_t pcf8574_write_module(uint8_t address, uint8_t binary_output);

/**
 * @brief Read one pin.
 *
 * The PCF8574 transfers a full port byte over I2C; this function extracts the
 * requested pin's raw electrical level from that byte.
 *
 * @param pin Global pin index in the range 0-63.
 * @return Operation status in @c status and the pin's raw level (0 or 1) in
 *         @c read_result. Output polarity is not applied to read values.
 */
pcf8574_response_t pcf8574_read(uint8_t pin);

/**
 * @brief Read all eight pins of one module.
 *
 * The raw physical port byte is also saved in @c pcf8574_pin_arr.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @return Operation status in @c status and the raw port byte in
 *         @c read_result.
 */
pcf8574_response_t pcf8574_read_module(uint8_t address);

/**
 * @brief Configure one pin for active-high output logic.
 *
 * This changes the driver's polarity setting; it does not perform an I2C
 * transfer.
 *
 * @param pin Global pin index in the range 0-63.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_active_high(uint8_t pin);

/**
 * @brief Configure all pins of one module for active-high output logic.
 *
 * This changes the driver's polarity setting; it does not perform an I2C
 * transfer.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_active_high_module(uint8_t address);

/**
 * @brief Configure one pin for active-low output logic.
 *
 * This changes the driver's polarity setting; it does not perform an I2C
 * transfer.
 *
 * @param pin Global pin index in the range 0-63.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_active_low(uint8_t pin);

/**
 * @brief Configure all pins of one module for active-low output logic.
 *
 * This changes the driver's polarity setting; it does not perform an I2C
 * transfer.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @return Operation status in @c status.
 */
pcf8574_response_t pcf8574_active_low_module(uint8_t address);

/**
 * @brief Read and log all pin levels of one module.
 *
 * @param address 7-bit I2C address in the range 0x20-0x27.
 * @return The result and status from @ref pcf8574_read_module.
 */
pcf8574_response_t pcf8574_dump_module(uint8_t address);

/**
 * @brief Attempt to read and log modules at addresses 0x20-0x27.
 *
 * This function continues through the full address range. Its current
 * implementation returns @c ESP_OK after the loop even if individual module
 * reads fail; use @ref pcf8574_dump_module when the per-module status is
 * needed.
 *
 * @return Status after completing the address scan.
 */
pcf8574_response_t pcf8574_dump_all_modules(void);

#ifdef __cplusplus
}
#endif
