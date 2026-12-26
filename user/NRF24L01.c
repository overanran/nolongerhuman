
#include "NRF24L01.h"


#define NRF_CHANNEL       0
#define NRF_ADDRESS_LEN   5
#define NRF_DATA_LEN      32

static uint8_t NRF_Address[5] =
{
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

static void NRF_DelayMs(uint32_t ms)
{
    SysTick->LOAD = SystemCoreClock / 1000 - 1;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk |
                    SysTick_CTRL_ENABLE_Msk;

    while(ms--)
    {
        while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0);
    }

    SysTick->CTRL = 0;
}

static void NRF_DelayShort(void)
{
    volatile uint32_t i;

    for(i = 0; i < 1000; i++)
    {
        __NOP();
    }
}


void NRF24L01_SPI_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    SPI_InitTypeDef SPI_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |
                           RCC_APB2Periph_GPIOB |
                           RCC_APB2Periph_SPI1, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    NRF24L01_CE(0);
    NRF24L01_CSN(1);

    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
    SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_16;
    SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
    SPI_InitStructure.SPI_CRCPolynomial = 7;

    SPI_Init(SPI1, &SPI_InitStructure);
    SPI_Cmd(SPI1, ENABLE);
}


uint8_t SPI_ReadWriteByte(uint8_t data)
{
    uint8_t received;

    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);

    SPI_I2S_SendData(SPI1, data);

    while(SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);

    received = (uint8_t)SPI_I2S_ReceiveData(SPI1);

    return received;
}


uint8_t NRF24L01_ReadReg(uint8_t address)
{
    uint8_t data;

    NRF24L01_CSN(0);

    SPI_ReadWriteByte(R_REGISTER | address);
    data = SPI_ReadWriteByte(0xFF);

    NRF24L01_CSN(1);

    return data;
}

void NRF24L01_WriteReg(uint8_t address, uint8_t data)
{
    NRF24L01_CSN(0);

    SPI_ReadWriteByte(W_REGISTER | address);
    SPI_ReadWriteByte(data);

    NRF24L01_CSN(1);
}


void NRF24L01_WriteBuf(uint8_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t i;

    NRF24L01_CSN(0);

    SPI_ReadWriteByte(W_REGISTER | reg);

    for(i = 0; i < len; i++)
    {
        SPI_ReadWriteByte(buf[i]);
    }

    NRF24L01_CSN(1);
}

void NRF24L01_ReadBuf(uint8_t reg, uint8_t *buf, uint8_t len)
{
    uint8_t i;

    NRF24L01_CSN(0);

    SPI_ReadWriteByte(R_REGISTER | reg);

    for(i = 0; i < len; i++)
    {
        buf[i] = SPI_ReadWriteByte(0xFF);
    }

    NRF24L01_CSN(1);
}


void NRF24L01_Init_TX(void)
{
    NRF24L01_CE(0);
    NRF24L01_CSN(1);

    NRF_DelayMs(5);

    /* ?? FIFO ????? */
    NRF24L01_WriteReg(STATUS, 0x70);
    NRF24L01_WriteReg(FLUSH_TX, 0xFF);
    NRF24L01_WriteReg(FLUSH_RX, 0xFF);

    NRF24L01_WriteReg(EN_AA, 0x01);

    NRF24L01_WriteReg(EN_RXADDR, 0x01);

    NRF24L01_WriteReg(SETUP_AW, 0x03);

    NRF24L01_WriteReg(SETUP_RETR, 0x1A);

    NRF24L01_WriteReg(RF_CH, NRF_CHANNEL);

    NRF24L01_WriteReg(RF_SETUP, 0x0F);

    NRF24L01_WriteBuf(TX_ADDR, NRF_Address, NRF_ADDRESS_LEN);

    NRF24L01_WriteBuf(RX_ADDR_P0, NRF_Address, NRF_ADDRESS_LEN);
    NRF24L01_WriteReg(RX_PW_P0, NRF_DATA_LEN);

    NRF24L01_WriteReg(CONFIG, 0x0E);

    NRF_DelayMs(2);
}


void NRF24L01_Init_RX(void)
{
    NRF24L01_CE(0);
    NRF24L01_CSN(1);

    NRF_DelayMs(5);

    NRF24L01_WriteReg(STATUS, 0x70);
    NRF24L01_WriteReg(FLUSH_TX, 0xFF);
    NRF24L01_WriteReg(FLUSH_RX, 0xFF);

    NRF24L01_WriteReg(EN_AA, 0x01);

    NRF24L01_WriteReg(EN_RXADDR, 0x01);

    NRF24L01_WriteReg(SETUP_AW, 0x03);

    NRF24L01_WriteReg(SETUP_RETR, 0x1A);

    NRF24L01_WriteReg(RF_CH, NRF_CHANNEL);

    NRF24L01_WriteReg(RF_SETUP, 0x0F);

    NRF24L01_WriteBuf(RX_ADDR_P0, NRF_Address, NRF_ADDRESS_LEN);

    NRF24L01_WriteReg(RX_PW_P0, NRF_DATA_LEN);


    NRF24L01_WriteReg(CONFIG, 0x0F);

    NRF_DelayMs(2);


    NRF24L01_CE(1);
}



uint8_t NRF24L01_TxPacket(uint8_t *data)
{
    uint32_t timeout;
    uint8_t status;

    NRF24L01_CE(0);

    /* ?????? */
    NRF24L01_WriteReg(STATUS, 0x70);

    /* ???? FIFO */
    NRF24L01_WriteReg(FLUSH_TX, 0xFF);

    /* ?????? */
    NRF24L01_CSN(0);

    SPI_ReadWriteByte(W_TX_PAYLOAD);

    for(timeout = 0; timeout < NRF_DATA_LEN; timeout++)
    {
        SPI_ReadWriteByte(data[timeout]);
    }

    NRF24L01_CSN(1);

    /* CE ???? 10us,???? */
    NRF24L01_CE(1);
    NRF_DelayShort();
    NRF24L01_CE(0);

    /* ?????? */
    for(timeout = 0; timeout < 200000; timeout++)
    {
        status = NRF24L01_ReadReg(STATUS);

        if(status & 0x20)
        {
            NRF24L01_WriteReg(STATUS, 0x20);
            return 1;
        }

        if(status & 0x10)
        {
            NRF24L01_WriteReg(STATUS, 0x10);
            return 0;
        }
    }

    return 0;
}

/* ================= ????? ================= */

/* ?? 1:????
   ?? 0:?????? */

uint8_t NRF24L01_RxPacket(uint8_t *data)
{
    uint8_t status;
    uint8_t i;

    status = NRF24L01_ReadReg(STATUS);

    if(status & 0x40)
    {
        NRF24L01_CSN(0);

        SPI_ReadWriteByte(R_RX_PAYLOAD);

        for(i = 0; i < NRF_DATA_LEN; i++)
        {
            data[i] = SPI_ReadWriteByte(0xFF);
        }

        NRF24L01_CSN(1);

        /* ???????? */
        NRF24L01_WriteReg(STATUS, 0x40);

        return 1;
    }

    return 0;
}
