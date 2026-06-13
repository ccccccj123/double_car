/*
 * SPI_Wifi.h
 *
 *  Created on: 2025年1月16日
 *      Author: Linzekai
 */

#ifndef CODE_SPI_WIFI_H_
#define CODE_SPI_WIFI_H_


#define WIFI_SSID_TEST          "iPhone Pura 70"
#define WIFI_PASSWORD_TEST      "111222333"  // 如果需要连接的WIFI 没有密码则需要将 这里 替换为 NULL
extern uint8 image_copy[MT9V03X_H][MT9V03X_W];

void SPI_WIFI_Init(void);
void seekfree_Init(void);
void SPI_Wifi(void);

#endif /* CODE_SPI_WIFI_H_ */
