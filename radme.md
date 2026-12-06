# A library for interfacing with the BMP180 temperature and atmospheric pressure sensor, based on the STM32 HAL platform (tested using an STM32F401RET6 microcontroller on a Nucleo-F401RE development board, paired with a GY-68 module containing the BMP180 sensor)

![Cover](./pics/repo_cover.png "Cover")

**ChatGPT neural network were used for programming, document analysis, electronic circuit board layout design, and writing notes for the device.**

## Preamble

The rights to the information sources I have used belong to their respective owners. Namely:

- ST Microelectronics N.V.
  - [Main page](https://www.st.com/content/st_com/en.html)
  - [Nucleo-F401RE product page](https://www.st.com/en/evaluation-tools/nucleo-f401re.html)
  - [Buy Nucleo-F401RE](https://www.amazon.com/NUCLEO-F401RE-Nucleo-64-Development-STM32F401RE-connectivity/dp/B07JYBPWN4/ref=sr_1_1?crid=ZJW6ZDCRLM3W&dib=eyJ2IjoiMSJ9.oj-z-2bHJu4YTsYfS4Iie1NAgyDbZBKDnLXi7KZ2n-JMUReBGQ3lc4-giyHTyUqHBdYW21CuLIgN9ok_RPuS0uQZaihpwdbYt-Fst4ZswA_KX3vOokgTzNQk9BZkgEyIIrvuSqr5GhHZIUPBP-epLqAz4MiTgzvbV96206XfGIy8CQ-vxE3-TbOyGaAOWK29OA4CZgjssW-vXIust5mf-YgWcz1XRekqcJ_WwGjhvxI.vlSphRAEe8C0zHEoMhhzOOqPjl1k8dPE50TsW_CdCP4&dib_tag=se&keywords=nucleo+f401re&qid=1796545062&sprefix=nucleo+f401%2Caps%2C256&sr=8-1)
- Figma, Inc.
  - [Main page](https://figma.com)
- Robert Bosch GmbH
  - [Main page](https://bosch.com)
  - [Buy BMP180](https://www.alibaba.com/product-detail/BMP180-LGA-7-Electronic-Components-SENSOR_1601208570371.html?mark=google_shopping&pcy=es_es&src=sem_ggl&field=UG&from=sem_ggl&cmpgn=22405016635&adgrp=178116340235&fditm=&tgt=pla-2319447103331&locintrst=&locphyscl=2724&mtchtyp=&ntwrk=g&device=c&dvcmdl=&creative=743512193740&plcmnt=&plcmntcat=&aceid=&position=&gad_source=1&gad_campaignid=22405016635&gclid=Cj0KCQiArNTYBhCTARIsAFDons-eChIKRlgjgMiUVY1R-9OAfAzyzXu1MUh9FVahHLawKEMdDQWOLicaAiPwEALw_wcB)
  - [Buy GY-68](https://www.amazon.com/WCDZSU-Temperature-Pressure-Interface-Operation/dp/B0HLRRS6YY/ref=sr_1_12_sspa?dib=eyJ2IjoiMSJ9.FrcAM4rivg46K4NfQtV1rJjksfYsTP8BXfAyoy4QQxP-vpXnUjQP2N0O6bmdJZtsBW2OZGZwvP6A1BQDLpCd2y1EjOJBpojT_lNr_Dj4wLeyemQQIVnkQgc_-YpNt-AxwGmJJ3A4jYAFpBTL4QHdmK5GIhsx6uJFqrY9I9u8gLqYW6T8Sm0-1jyT31nyblrx6nnUfV58bnH0UlA6xm5zlyu-Mv_fPI2N3tzQc2Kxbao.CxhYT81dap7JyoJ5Hq_miITojs8SJBjJCfbKCGY8bkw&dib_tag=se&keywords=bmp180&qid=1796544996&sr=8-12-spons&sp_csd=d2lkZ2V0TmFtZT1zcF9tdGY&psc=1)
- GitHub, Inc. (Microsoft Corporation)
  - [Main page](https://github.com)
- OpenAI, Inc.
  - [Main page](https://openai.com)
  - [ChatGPT](https://chatgpt.com)
- Alphabet Inc. (Google LLC.)
  - [Main page](https://google.com)
  - [Google Gemini](https://gemini.google.com)
- Interbird Inc. (alldatasheet.es/alldatasheet.com)
  - [Main page](https://alldatasheet.com)
- Amazon Inc.
  - [Main page](https://amazon.com)

Used documentation:

- Robert Bosch GmbH
  - [Main BMP180 datasheet (BST-BMP180-DS000-09, 5 April 2013, version: 2.5)](https://cdn-shop.adafruit.com/datasheets/BST-BMP180-DS000-09.pdf)
- ST Microelectronics N.V.
  - [Main STM32F401xx datasheet (STM32F401xD STM32F401xE, February 2026, DS10086 Rev 5)](https://www.st.com/resource/en/datasheet/stm32f401re.pdf)
  - [Main STM32F401xx reference manual (RM0368, January 2025, RM0368 Rev 6)](https://www.st.com/resource/en/reference_manual/rm0368-stm32f401xbc-and-stm32f401xde-advanced-armbased-32bit-mcus-stmicroelectronics.pdf)
  - [Main Nucleo-F401RE datasheet (NUCLEO-XXXXRX, November 2016, DocID025838 Rev 8)](https://www.alldatasheet.es/datasheet-pdf/pdf/883113/STMICROELECTRONICS/NUCLEO-F401RE.html)

## Description

This is a small software driver for the BMP180 capacitive fingerprint sensor, manufactured by Bosch (Robert Bosch GmbH) (Germany, Stuttgart).

## Repository's files

The repository contains the following files:

1. `bmp180_driver.c` — the file containing the main source code.
2. `bmp180_driver.h` — the primary header file, which should be included in your project's `main.h`.
3. `bmp180_driver_conf.h` — a configuration file where you can specify the I2C port (by selecting the name of your `I2C_HandleTypeDef` structure  object), define parameters such as transmission timeouts (for `HAL_I2C_Transmit`) and packet lengths, and enable debug mode. (Note: When debug mode is set to 1, packets are received via `HAL_I2C_Receive`)
