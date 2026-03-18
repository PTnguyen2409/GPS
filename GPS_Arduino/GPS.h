#ifndef GPS_H
#define GPS_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>
#include "driver/uart.h"

typedef struct {

    float latitude; // vĩ độ (số thập phân)
    int degrees_latitude; // góc vĩ độ
    int minutes_latitude; // phút vĩ độ
    float seconds_latitude; // giây vĩ độ
    char latitude_hemisphere; // bán cầu vĩ độ

    float longitude; // kinh độ
    int degrees_longitude; // góc kinh độ
    int minutes_longitude; // phút kinh độ
    float seconds_longitude; // giây kinh độ
    char longitude_hemisphere; // bán cầu kinh độ

    float degrees_direction; // hướng độ
    char direction[32]; // hướng dạng chữ
    float speed; // tốc độ km/h
} Location;

typedef struct{
    int day;
    int month;
    int year;

    int hour;
    int minute;
    int second;

    float speed_knots; // tốc độ hải lý knots
    float altitude; // độ cao so với mực nước biển m
    float geoid_separation; // khoảng cách giữa mực nước biển với mặt hình học ellipsoid m 
    int satellites_used; // vệ tinh sử dụng
} More;

extern Location gps;
extern More gpsplus;

void gps_init(uart_port_t uart_num);
void gps_read_data(void);
#ifdef __cplusplus
}
#endif

#endif