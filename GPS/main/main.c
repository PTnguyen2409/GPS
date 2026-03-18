#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "GPS.h"

#include "driver/uart.h"
#define UART_PORT UART_NUM_2
#define TXD_PIN 33
#define RXD_PIN 32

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

void app_main(void)
{
    setup_uart();
    gps_init(UART_PORT);

    while (1)
    {
        gps_read_data();

        printf("\n---- GPS ----\n");
        printf("Vĩ độ: %.6f%c -> %d°%d'%f''%c \n", 
            gps.latitude, 
            gps.latitude_hemisphere, 
            gps.degrees_latitude, 
            gps.minutes_latitude, 
            gps.seconds_latitude, 
            gps.latitude_hemisphere);


        printf("Kinh độ: %.6f%c -> %d°%d'%f''%c \n", 
            gps.longitude, 
            gps.longitude_hemisphere, 
            gps.degrees_longitude, 
            gps.minutes_longitude, 
            gps.seconds_longitude, 
            gps.longitude_hemisphere);


        printf("Tốc độ: %.2f km/h\n", gps.speed);
        printf("Hướng: %.2f° %s\n\n", gps.degrees_direction,gps.direction);


        printf("Thời gian: Ngày %d tháng %d năm %d  %d",gpsplus.day,gpsplus.month,gpsplus.year,gpsplus.hour);
        if (gpsplus.minute < 10) printf(":0%d",gpsplus.minute);
        else printf(":%d",gpsplus.minute);
        if (gpsplus.second < 10) printf(":0%d",gpsplus.second);
        else printf(":%d",gpsplus.second);

        printf("\nTốc độ hải lý: %.2f knots\n", gpsplus.speed_knots);
        printf("Độ cao so với mực nước biển: %.2f m\n", gpsplus.altitude);
        printf("Khoảng cách giữa mực nước biển và mặt phẳng ellipsoid: %.2f\n", gpsplus.geoid_separation);
        printf("Số vệ tinh sử dụng: %d\n", gpsplus.satellites_used);
        

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}   