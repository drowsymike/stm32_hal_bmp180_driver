/**
 * @file bmp180_driver.c
 * @author Mike (michael.a.strangewood@gmail.com)
 * @version 0.1
 * @date 2026-06-12
 * 
 */

/*--Includes-----------------------------------------------------------------*/

#include "bmp180_driver.h"

/*--Structures---------------------------------------------------------------*/

bmp180_calib_t bmp180_calib;

/*--Debug weak func implementation-------------------------------------------*/

__weak void debug_callback(const uint8_t* msg) {
	HAL_UART_Transmit(&uart_port, msg, 32, uart_timeout);
}

/*--Function bodies----------------------------------------------------------*/

int32_t bmp180_get_temperature(void) {
	uint8_t buf[2];
    if (HAL_I2C_Mem_Read(&hi2c1, bmp180_i2c_address, bmp180_out_msb_reg_addr, I2C_MEMADD_SIZE_8BIT, buf, 2, 100) != HAL_OK) {
        return -1;
    }
    int32_t ut = ((int32_t)buf[0] << 8) | buf[1];
    int32_t x1 = ((ut - (int32_t)AC6) * (int32_t)AC5) >> 15;
    int32_t x2 = ((int32_t)MC << 11) / (x1 + MD);
    B5 = x1 + x2;

	#if __debug == 1
		if (HAL_UART_Receive(&uart_port, receive_data, sizeof(receive_data), uart_timeout) == HAL_OK) {
			//debug_callback("Package received succesfully\n");
		}
	#endif

    return (B5 + 8) >> 4;
}

int32_t bmp180_get_pressure(void) {
    uint8_t buf[3];
    if (HAL_I2C_Mem_Read(&hi2c1, bmp180_i2c_address, bmp180_out_msb_reg_addr, I2C_MEMADD_SIZE_8BIT, buf, 3, 100) != HAL_OK) {
        return -1;
    }
    int32_t up = (((int32_t)buf[0] << 16) | ((int32_t)buf[1] << 8) | buf[2]) >> (8 - OSS);
    int32_t b6 = B5 - 4000;
    int32_t b6_sq = (b6 * b6) >> 12;
    int32_t x1 = ((int32_t)B2 * b6_sq) >> 11;
    int32_t x2 = ((int32_t)AC2 * b6) >> 11;
    int32_t x3 = x1 + x2;
    int32_t b3 = (((((int32_t)AC1 * 4) + x3) << OSS) + 2) >> 2;
    x1 = ((int32_t)AC3 * b6) >> 13;
    x2 = ((int32_t)B1 * b6_sq) >> 16;
    x3 = ((x1 + x2) + 2) >> 2;
    uint32_t b4 = ((uint32_t)AC4 * (uint32_t)(x3 + 32768)) >> 15;
    uint32_t b7 = ((uint32_t)up - b3) * (50000UL >> OSS);
    int32_t p;
    if (b7 < 0x80000000UL) {
        p = (b7 << 1) / b4;
    } else {
        p = (b7 / b4) << 1;
    }
    x1 = (p >> 8) * (p >> 8);
    x1 = (x1 * 3038) >> 16;
    x2 = (-7357 * p) >> 16;
    p += (x1 + x2 + 3791) >> 4;

	#if __debug == 1
		if (HAL_UART_Receive(&uart_port, receive_data, sizeof(receive_data), uart_timeout) == HAL_OK) {
			//debug_callback("Package received succesfully\n");
		}
	#endif

    return p;
}

HAL_StatusTypeDef bmp180_get_coefficients(void) {
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, bmp180_i2c_address, 
		BMP180_REG_CALIB_START, I2C_MEMADD_SIZE_8BIT, (uint8_t*)&bmp180_calib, 
		sizeof(bmp180_calib), 100
	);
    if (status != HAL_OK) {
        return status;
    }
    uint16_t *ptr = (uint16_t*)&bmp180_calib;
    for (uint8_t i = 0; i < 11; i++) {
        // __REV16 — a standard ARM CMSIS instruction (executes in 1 clock cycle)
		// If CMSIS is not used, it can be replaced with: ptr[i] = (ptr[i] << 8) | (ptr[i] >> 8);
        ptr[i] = __REV16(ptr[i]); 
    }

	#if __debug == 1
		if (HAL_UART_Receive(&uart_port, receive_data, sizeof(receive_data), uart_timeout) == HAL_OK) {
			//debug_callback("Package received succesfully\n");
		}
	#endif

    return HAL_OK;
}