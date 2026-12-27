/**
 * @file bmp180_driver.h
 * @author Mike (michael.a.strangewood@gmail.com)
 * @version 0.1
 * @date 2026-06-12
 * 
 */

/*
    Ensure that the data transfer rate used on the I2C bus does not exceed 3.4 GHz
    Please note that the documentation states the maximum data conversion time in the registers is 4.5 milliseconds
*/

/*--Includes-----------------------------------------------------------------*/

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include <errno.h>

/*--Static global defines for whole project----------------------------------*/

#define OSS 0
#define receiving_package_size
#define BMP180_REG_CALIB_START 0xAA
#define i2c_timeout 100
#define uart_timeout 100
#define __debug 1 

#define bmp180_i2c_address 0b1110111

#define bmp180_out_xlsb_reg_addr 0xF8
#define bmp180_out_lsb_reg_addr 0xF7
#define bmp180_out_msb_reg_addr 0xF6
#define bmp180_ctrl_meas_reg_addr  0xF4
#define bmp180_soft_reset_reg_addr 0xE0
#define bmp180_id_reg_addr 0xD0

/*--Structures---------------------------------------------------------------*/

typedef struct {
    int16_t  AC1;
    int16_t  AC2;
    int16_t  AC3;
    uint16_t AC4;
    uint16_t AC5;
    uint16_t AC6;
    int16_t  B1;
    int16_t  B2;
    int16_t  MB;
    int16_t  MC;
    int16_t  MD;
} bmp180_calib_t;

/*--Function headers---------------------------------------------------------*/

/**
 * @brief Weak implementation of debug_callback
 * 
 * @param msg 
 */
__weak void debug_callback(const uint8_t* msg);

/**
 * @brief Function for retrieving air temperature data from a sensor
 * 
 * @return int32_t 
 */
int32_t bmp180_get_temperature(void);

/**
 * @brief Function for retrieving atmospheric pressure data from a sensor
 * 
 * @return int32_t 
 */
int32_t bmp180_get_pressure(void);

/**
 * @brief Function for obtaining calibration values
 * 
 * @return HAL_StatusTypeDef
 */
HAL_StatusTypeDef bmp180_get_coefficients(void);
