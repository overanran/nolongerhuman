
#ifndef __NRF24L01_H
#define __NRF24L01_H

#include "stm32f10x.h"
#include <stdint.h>


#define R_REGISTER      0x00
#define W_REGISTER      0x20
#define R_RX_PAYLOAD    0x61
#define W_TX_PAYLOAD    0xA0
#define FLUSH_TX        0xE1
#define FLUSH_RX        0xE2
#define NOP             0xFF


#define CONFIG          0x00
#define EN_AA           0x01
#define EN_RXADDR       0x02
#define SETUP_AW        0x03
#define SETUP_RETR      0x04
#define RF_CH           0x05
#define RF_SETUP        0x06
#define STATUS          0x07
#define RX_ADDR_P0      0x0A
#define TX_ADDR         0x10
#define RX_PW_P0        0x11
#define FIFO_STATUS     0x17


#define NRF24L01_CE(x)  GPIO_WriteBit(GPIOB, GPIO_Pin_0, (BitAction)(x))
#define NRF24L01_CSN(x) GPIO_WriteBit(GPIOB, GPIO_Pin_1, (BitAction)(x))


#define NRF24L01_DATA_LEN  32


void NRF24L01_SPI_Init(void);

uint8_t SPI_ReadWriteByte(uint8_t data);

uint8_t NRF24L01_ReadReg(uint8_t address);
void NRF24L01_WriteReg(uint8_t address, uint8_t data);

void NRF24L01_ReadBuf(uint8_t reg, uint8_t *buf, uint8_t len);
void NRF24L01_WriteBuf(uint8_t reg, uint8_t *buf, uint8_t len);

void NRF24L01_Init_TX(void);
void NRF24L01_Init_RX(void);

uint8_t NRF24L01_TxPacket(uint8_t *data);
uint8_t NRF24L01_RxPacket(uint8_t *data);

#endif
