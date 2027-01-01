#include <stddef.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "rf-PCF8574.h"

#define I2C_MASTER_PORT             I2C_NUM_0
#define I2C_MASTER_SDA              GPIO_NUM_8
#define I2C_MASTER_SCL              GPIO_NUM_9
#define I2C_MASTER_INTERNAL_PULL_UP false
#define PCF8574_ADDRESS             0x20
#define LED_DELAY_MS                100

static i2c_master_bus_handle_t master_handler;

static void i2c_init(void)
{
    i2c_master_bus_config_t master_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_MASTER_PORT,
        .scl_io_num = I2C_MASTER_SCL,
        .sda_io_num = I2C_MASTER_SDA,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = I2C_MASTER_INTERNAL_PULL_UP,
    };

    ESP_ERROR_CHECK(i2c_new_master_bus(&master_config, &master_handler));
}

static void delay_ms(uint32_t milliseconds)
{
    vTaskDelay(pdMS_TO_TICKS(milliseconds));
}

static void single_led_blink(void)
{
    pcf8574_write(1, pcf8574_HIGH);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_LOW);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_HIGH);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_LOW);
    delay_ms(LED_DELAY_MS);
}

static void double_led_blink(void)
{
    pcf8574_write(1, pcf8574_HIGH);
    pcf8574_write(3, pcf8574_HIGH);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_LOW);
    pcf8574_write(3, pcf8574_LOW);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_HIGH);
    pcf8574_write(3, pcf8574_HIGH);
    delay_ms(LED_DELAY_MS);
    pcf8574_write(1, pcf8574_LOW);
    pcf8574_write(3, pcf8574_LOW);
    delay_ms(LED_DELAY_MS);
}

static void led_chaser_forward(void)
{
    const uint8_t patterns[] = {
        0b00000000,
        0b00000001,
        0b00000011,
        0b00000110,
        0b00001100,
        0b00011000,
        0b00110000,
        0b01100000,
        0b11000000,
        0b10000000,
        0b00000000,
    };

    for (size_t i = 0; i < sizeof(patterns); i++) {
        pcf8574_write_module(PCF8574_ADDRESS, patterns[i]);
        delay_ms(LED_DELAY_MS);
    }
}

static void led_chaser_bounce(void)
{
    const uint8_t patterns[] = {
        0b00000000,
        0b00011000,
        0b00100100,
        0b01000010,
        0b10000001,
        0b01000010,
        0b00100100,
        0b00011000,
        0b00000000,
    };

    for (size_t i = 0; i < sizeof(patterns); i++) {
        pcf8574_write_module(PCF8574_ADDRESS, patterns[i]);
        delay_ms(LED_DELAY_MS);
    }
}

void app_main(void)
{
    i2c_init();

    pcf8574_response_t result = pcf8574_init(master_handler);
    if (result.status != ESP_OK) {
        return;
    }

    pcf8574_set_module_mode(PCF8574_ADDRESS, pcf8574_OUTPUT);
    pcf8574_active_low_module(PCF8574_ADDRESS);

    while (true) {
        single_led_blink();
        delay_ms(500);
        double_led_blink();
        delay_ms(500);
        led_chaser_forward();
        delay_ms(500);
        led_chaser_bounce();
        delay_ms(500);
    }
}
