#ifndef LPSPI_REG_H_
#define LPSPI_REG_H_

#include <stdint.h>

/* Init LPSPI0 master mode */
void LPSPI0_Init(void);

/* SPI transfer 1 byte */
uint8_t LPSPI0_Transfer(uint8_t data);

/* Init SPI interrupt */
void LPSPI0_Init_IT(void);

/* Start async transfer */
void LPSPI0_Transmit_IT(uint8_t data);

/* Callback khi nhận xong */
void LPSPI0_RxCallback(uint8_t data);

void LPSPI0_IRQHandler(void);
void NVIC_SetPriority_Raw(uint32_t irq, uint8_t priority);
void NVIC_EnableIRQ_Raw(uint32_t irq);
#endif /* LPSPI_REG_H_ */
