/**
 * @file bmp180_driver_conf.h
 * @author Mike (michael.a.strangewood@gmail.com)
 * @version 0.1
 * @date 2026-06-12
 * 
 */

#ifndef bmp180_driver_conf_h
#define bmp180_driver_conf_h

/*--Includes-----------------------------------------------------------------*/

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <errno.h>

/*--Extern objects and defs of it for driver---------------------------------*/

extern I2C_HandleTypeDef hi2c2;
#define i2c_port hi2c2
extern UART_HandleTypeDef uart_debug_port;
#define uart_debug_port huart1

/*--Interface of defining the global project values--------------------------*/

#define bmp180_i2c_standalone_address 0b1110111
#define bmp180_i2c_write_address 0b11101110
#define bmp180_i2c_read_address 0b11101111

#define i2c_timeout 100
#define __debug 1 

/*---------------------------------------------------------------------------*/

#endif