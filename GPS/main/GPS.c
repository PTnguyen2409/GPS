#include "GPS.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

static uart_port_t gps_uart;
#define BUF_SIZE 1024

Location gps;
More gpsplus;

static char line[256];
static char cycle[2048];
static int line_idx = 0;
static uint8_t data[BUF_SIZE];

static  int time;
static  int day;

void gps_init(uart_port_t uart_num)
{
    gps_uart = uart_num;
}

static void parse_GNRMC(char *cycle)
{
    char *line = strstr(cycle, "$GNRMC");
    if(line == NULL) return;

    int comma_count = 0;
    char field[32];
    int field_idx = 0;

    for (int i = 0; line[i] != '\0' && line[i] != '*'; i++)
    {
        if (line[i] == ',')
        {
            field[field_idx] = '\0';
            comma_count++;

            if (comma_count == 2) time = atof(field);
            if (comma_count == 4) gps.latitude = atof(field);
            if (comma_count == 5) gps.latitude_hemisphere = field[0];
            if (comma_count == 6) gps.longitude = atof(field);
            if (comma_count == 7) gps.longitude_hemisphere = field[0];
            if (comma_count == 9) gps.degrees_direction = atof(field);
            if (comma_count == 10) day = atoi(field);

            field_idx = 0;
        }
        else
        {
            field[field_idx++] = line[i];
        }
    }
}

static void parse_GNVTG(char *cycle)
{
    char *line = strstr(cycle, "$GNVTG");
    if(line == NULL) return;

    int comma_count = 0;
    char field[20];
    int field_idx = 0;

    for (int i = 0; line[i] != '\0' && line[i] != '*'; i++)
    {
        if (line[i] == ',')
        {
            field[field_idx] = '\0';
            comma_count++;

            if (comma_count == 6) gpsplus.speed_knots = atof(field);
            if (comma_count == 8) gps.speed = atof(field);

            field_idx = 0;
        }
        else
        {
            field[field_idx++] = line[i];
        }
    }
}

static void parse_GNGGA(char *cycle)
{
    char *line = strstr(cycle, "$GNGGA");
    if(line == NULL) return;

    int comma_count = 0;
    char field[32];
    int field_idx = 0;

    for (int i = 0; line[i] != '\0' && line[i] != '*'; i++)
    {
        if (line[i] == ',')
        {
            field[field_idx] = '\0';
            comma_count++;

            if (comma_count == 8) gpsplus.satellites_used = atoi(field);
            if (comma_count == 10) gpsplus.altitude = atof(field);
            if (comma_count == 12) gpsplus.geoid_separation = atof(field);

            field_idx = 0;
        }
        else
        {
            field[field_idx++] = line[i];
        }
    }
}

static char* get_direction(float deg)
{
    if ((deg >= 337.5 && deg <= 360) || (deg >= 0 && deg < 22.5)) return "North";
    else if (deg >= 22.5 && deg < 67.5) return "North East";
    else if (deg >= 67.5 && deg < 112.5) return "East";
    else if (deg >= 112.5 && deg < 157.5) return "South East";
    else if (deg >= 157.5 && deg < 202.5) return "South";
    else if (deg >= 202.5 && deg < 247.5) return "South West";
    else if (deg >= 247.5 && deg < 292.5) return "West";
    else if (deg >= 292.5 && deg < 337.5) return "North West";
    else return "No Move";

}

void gps_read_data()
{
    int len = uart_read_bytes(gps_uart, data, BUF_SIZE - 1, pdMS_TO_TICKS(100));

    if (len <= 0) return;

    for (int i = 0; i < len; i++)
    {
        char c = data[i];

        if (c == '\n')
        {
            line[line_idx] = 0;
            line_idx = 0;

            if (strstr(line, "$GNRMC"))
            {
                parse_GNRMC(cycle);
                parse_GNVTG(cycle);
                parse_GNGGA(cycle);



                strcpy(cycle, "");
            }

            strcat(cycle, line);
            strcat(cycle, "\n");
        }
        else
        {
            line[line_idx++] = c;
        }
    }

    if (gpsplus.satellites_used != 0){
        gpsplus.hour = time / 10000 + 7;
        gpsplus.minute = (time - (gpsplus.hour-7) *10000) / 100;
        gpsplus.second = (time - ((gpsplus.hour-7)*10000+gpsplus.minute*100));
        if (gpsplus.hour >= 24 ) gpsplus.hour = gpsplus.hour - 24;
        gpsplus.day = day / 10000;
        gpsplus.month = (day - gpsplus.day*10000) / 100;
        gpsplus.year = (day - (gpsplus.day*10000+gpsplus.month*100)) + 2000;
    }

    gps.degrees_latitude = gps.latitude / 100;
    gps.minutes_latitude = gps.latitude - gps.degrees_latitude*100;
    gps.seconds_latitude = (gps.latitude - (int)gps.latitude)*60;

    gps.degrees_longitude = gps.longitude / 100;
    gps.minutes_longitude = gps.longitude - gps.degrees_longitude*100;
    gps.seconds_longitude = (gps.longitude - (int)gps.longitude)*60;

    if (gps.speed <= 3) gps.degrees_direction = -1;
    strcpy(gps.direction, get_direction(gps.degrees_direction));

     
}