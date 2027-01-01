# PCF8574 I/O Extender

An ESP-IDF driver for controlling PCF8574 I/O expanders over I2C. The driver
supports up to eight 7-bit addresses, from `0x20` through `0x27`.

## Features

- Configure individual pins or an entire module as inputs or outputs.
- Write logical values to individual output pins or to a module.
- Read an individual pin or the complete 8-bit port.
- Configure active-high or active-low output polarity.
- Read and log pin states through ESP-IDF logging.

> The current implementation supports the standard PCF8574 address range
> `0x20`-`0x27`. PCF8574A addresses (`0x38`-`0x3F`) are not supported.

## Project layout

- `examples/led-chaser/` is a ready-to-build ESP-IDF LED chaser example.

- `main/` contains the example application and driver source files.
- `components/pcf8574/` contains the ESP-IDF component build definition and
  component manifest.
- The root `CMakeLists.txt` configures the ESP-IDF project.

To match the current project layout, the component CMake file references driver
sources in `main/`. This arrangement supports building the driver as a local
component in this project. To distribute the component independently, place
its source files and public header inside the component directory.

## Hardware

The example application in `main.c` uses the following I2C pins:

| Signal | GPIO |
|---|---:|
| SDA | GPIO 8 |
| SCL | GPIO 9 |

Connect the ESP32 and PCF8574 grounds. The example disables the ESP32's
internal I2C pull-ups, so provide suitable external pull-up resistors on SDA
and SCL. Ensure that the pull-up voltage is safe for the selected board.

The I2C address is selected using the module's `A0`, `A1`, and `A2` address
pins. `pcf8574_init()` registers handles for every address from `0x20` through
`0x27`; it does not detect which addresses have physical devices attached.
Transactions to addresses without a device will return an I2C error.

## Pin mapping and modes

Single-pin functions use a global pin index from `0` to `63`:

| Module address | Global pin indexes |
|---|---|
| `0x20` | 0-7 |
| `0x21` | 8-15 |
| `0x22` | 16-23 |
| ... | ... |
| `0x27` | 56-63 |

For a global pin index `pin`, the module index is `pin / 8` and the pin's
position within that module is `pin % 8`.

`pcf8574_set_module_mode(address, mask)` accepts an 8-bit mode mask. A set bit
(`1`) configures the corresponding pin as an input; a clear bit (`0`)
configures it as an output. For example, `0x0F` configures P0-P3 as inputs and
P4-P7 as outputs. Input latch bits must be high to release those pins for
reading.

## Build and flash

Activate the ESP-IDF environment, then run these commands from the project
root:

```text
idf.py set-target esp32c3
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with the board's serial port. If the correct target is already
configured in `sdkconfig`, the `set-target` command can be omitted.

## Usage example

The following example configures P0-P3 as inputs and P4-P7 as outputs, sets P4
to active-low logic, writes logical HIGH to P4, and reads P0:

```c
#include "driver/i2c_master.h"
#include "esp_log.h"
#include "rf-PCF8574.h"

static const char *TAG = "PCF8574_EXAMPLE";

void app_main(void)
{
    i2c_master_bus_config_t bus_config = {
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .i2c_port = I2C_NUM_0,
        .scl_io_num = GPIO_NUM_9,
        .sda_io_num = GPIO_NUM_8,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = false,
    };

    i2c_master_bus_handle_t bus_handle;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &bus_handle));

    pcf8574_response_t response = pcf8574_init(bus_handle);
    ESP_ERROR_CHECK(response.status);

    response = pcf8574_set_module_mode(0x20, 0x0F);
    ESP_ERROR_CHECK(response.status);

    response = pcf8574_active_low(4);
    ESP_ERROR_CHECK(response.status);

    response = pcf8574_write(4, pcf8574_HIGH);
    ESP_ERROR_CHECK(response.status);

    response = pcf8574_read(0);
    ESP_ERROR_CHECK(response.status);
    ESP_LOGI(TAG, "P0 raw level: %u", response.read_result);
}
```

`pcf8574_read()` returns the pin's raw electrical level (`0` or `1`) in
`read_result`. Read values are not converted using the output-polarity
configuration. Although the function reads only the requested pin's result,
the PCF8574 transfers the complete port byte over I2C; the driver extracts the
requested bit.

All driver functions return a `pcf8574_response_t`. Check `status` before using
an operation's result. The `read_result` field is meaningful only for read
operations.

## API reference

| Function | Description |
|---|---|
| `pcf8574_init(bus)` | Registers handles for addresses `0x20`-`0x27`. |
| `pcf8574_set_pin_mode(pin, mode)` | Configures one pin as an input or output. |
| `pcf8574_set_module_mode(address, mask)` | Configures all eight pins using a mode mask. |
| `pcf8574_write(pin, value)` | Writes a logical value to one output pin. |
| `pcf8574_write_module(address, value)` | Writes logical values to a module's outputs. |
| `pcf8574_read(pin)` | Reads one pin and returns its bit in `read_result`. |
| `pcf8574_read_module(address)` | Reads the complete port byte into `read_result`. |
| `pcf8574_active_high(pin)` / `pcf8574_active_low(pin)` | Configures one pin's output polarity. |
| `pcf8574_active_high_module(address)` / `pcf8574_active_low_module(address)` | Configures output polarity for a module. |
| `pcf8574_dump_module(address)` | Reads and logs one module's pin states. |
| `pcf8574_dump_all_modules()` | Attempts to read addresses `0x20`-`0x27`. |

For parameter ranges, return values, and additional details, see
[`include/rf-PCF8574.h`](include/rf-PCF8574.h).
