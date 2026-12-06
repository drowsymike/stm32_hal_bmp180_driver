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

#include "bmp180_driver_conf.h"

/*--Command codes------------------------------------------------------------*/

/*--Other defines------------------------------------------------------------*/

#define bmp180_i2c_write_cmd 0b0
#define bmp180_i2c_read_cmd 0b1

/*--R557 package static values-----------------------------------------------*/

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
 */
void bmp180_get_global_coefficients(void);
