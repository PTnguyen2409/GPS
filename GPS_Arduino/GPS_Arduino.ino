#include "GPS.h"
#include "driver/uart.h"

#define UART_PORT UART_NUM_2
#define TXD_PIN 17
#define RXD_PIN 18

void setup_uart()
{
    uart_config_t uart_config = {
        .baud_rate = 9600,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_driver_install(UART_PORT, 2048, 0, 0, NULL, 0);
    uart_param_config(UART_PORT, &uart_config);
    uart_set_pin(UART_PORT, TXD_PIN, RXD_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
}

void setup()
{
    Serial.begin(115200);

    setup_uart();
    gps_init(UART_PORT);
}

void loop()
{
    gps_read_data();

    Serial.println("---- GPS ----");

    Serial.print("Latitude: ");
    Serial.println(gps.latitude,6);

    Serial.print("Longitude: ");
    Serial.println(gps.longitude,6);

    Serial.print("Speed: ");
    Serial.println(gps.speed);

    Serial.print("Direction: ");
    Serial.println(gps.direction);

    Serial.print("Satellites: ");
    Serial.println(gpsplus.satellites_used);

    Serial.println("----------------");

    delay(1000);
}