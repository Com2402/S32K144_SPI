#include "lpspi_reg.h"
#include "clock_config.h"

static volatile uint8_t spi_tx_data;
static volatile uint8_t spi_rx_data;

void LPSPI0_Init(void)
{
    /* 1. Enable clock PORTB + LPSPI0 */
    CLOCK_EnablePort(PCC_PORTB_INDEX);
    CLOCK_EnablePeripheral(PCC_LPSPI0_INDEX, 6); // SPLLDIV2

    /* 2. Config pin mux */
    PORTB->PCR[2] = PORT_PCR_MUX(3); // SCK
    PORTB->PCR[3] = PORT_PCR_MUX(3); // MOSI
    PORTB->PCR[4] = PORT_PCR_MUX(3); // MISO
    PORTB->PCR[5] = PORT_PCR_MUX(3); // PCS0

    /* 3. Reset LPSPI0 */
    CLOCK_ResetPeripheral(PCC_LPSPI0_INDEX);

    /* 4. Disable LPSPI before config */
    LPSPI0->CR = 0;

    /* 5. Master mode */
    LPSPI0->CFGR1 =
        LPSPI_CFGR1_MASTER_MASK |
        LPSPI_CFGR1_NOSTALL_MASK;

    /* 6. Frame + mode + prescaler */
    LPSPI0->TCR =
        LPSPI_TCR_FRAMESZ(7) |    // 8-bit
        LPSPI_TCR_CPOL(0) |
        LPSPI_TCR_CPHA(0) |
        LPSPI_TCR_PRESCALE(2) |  // /4
        LPSPI_TCR_PCS(0);

    /* 7. Clock fine-tune (~1MHz) */
    LPSPI0->CCR =
        LPSPI_CCR_SCKDIV(18) |
        LPSPI_CCR_DBT(2) |
        LPSPI_CCR_PCSSCK(2) |
        LPSPI_CCR_SCKPCS(2);

    /* 8. Enable LPSPI */
    LPSPI0->CR = LPSPI_CR_MEN_MASK;
}

uint8_t LPSPI0_Transfer(uint8_t data)
{
    while (!(LPSPI0->SR & LPSPI_SR_TDF_MASK));
    LPSPI0->TDR = data;

    while (!(LPSPI0->SR & LPSPI_SR_RDF_MASK));
    return (uint8_t)LPSPI0->RDR;
}

void LPSPI0_Init_IT(void)
{
    /* Clock */
    CLOCK_EnablePort(PCC_PORTB_INDEX);
    CLOCK_EnablePeripheral(PCC_LPSPI0_INDEX, 6); // SPLLDIV2

    /* Pin mux */
    PORTB->PCR[2] = PORT_PCR_MUX(3);
    PORTB->PCR[3] = PORT_PCR_MUX(3);
    PORTB->PCR[4] = PORT_PCR_MUX(3);
    PORTB->PCR[5] = PORT_PCR_MUX(3);

    /* Reset */
    CLOCK_ResetPeripheral(PCC_LPSPI0_INDEX);
    LPSPI0->CR = 0;

    /* Master */
    LPSPI0->CFGR1 =
        LPSPI_CFGR1_MASTER_MASK |
        LPSPI_CFGR1_NOSTALL_MASK;

    /* Frame + mode */
    LPSPI0->TCR =
        LPSPI_TCR_FRAMESZ(7) |
        LPSPI_TCR_PRESCALE(2) |
        LPSPI_TCR_PCS(0);

    /* Clock ~1MHz */
    LPSPI0->CCR =
        LPSPI_CCR_SCKDIV(18) |
        LPSPI_CCR_DBT(2) |
        LPSPI_CCR_PCSSCK(2) |
        LPSPI_CCR_SCKPCS(2);

    /* Enable RX interrupt */
    LPSPI0->IER = LPSPI_IER_RDIE_MASK;

    /* Enable NVIC */
    /* Enable LPSPI0 interrupt */
    NVIC_SetPriority_Raw(LPSPI0_IRQn, 5);
    NVIC_EnableIRQ_Raw(LPSPI0_IRQn);

    /* Enable SPI */
    LPSPI0->CR = LPSPI_CR_MEN_MASK;
}

void NVIC_EnableIRQ_Raw(uint32_t irq)
{
	/*Tính vị trí bit trong thanh ghi 32-bit, tạo giá trị mask chỉ có 1 bit bật sau do gán vào thanh ghi*/
    S32_NVIC->ISER[irq >> 5] = (1UL << (irq & 0x1F));
}

void NVIC_SetPriority_Raw(uint32_t irq, uint8_t priority)
{
    /* Cortex-M4 chỉ dùng upper 4 bit */
    S32_NVIC->IP[irq] = (priority << 4);
}


void LPSPI0_Transmit_IT(uint8_t data)
{
    spi_tx_data = data;

    /* Enable TX interrupt */
    LPSPI0->IER |= LPSPI_IER_TDIE_MASK;
}


void LPSPI0_IRQHandler(void)
{
    uint32_t status = LPSPI0->SR;

    /* TX FIFO empty */
    if ((status & LPSPI_SR_TDF_MASK) &&
        (LPSPI0->IER & LPSPI_IER_TDIE_MASK))
    {
        LPSPI0->TDR = spi_tx_data;

        /* Disable TX interrupt sau khi gửi */
        LPSPI0->IER &= ~LPSPI_IER_TDIE_MASK;
    }

    /* RX FIFO has data */
    if (status & LPSPI_SR_RDF_MASK)
    {
        spi_rx_data = (uint8_t)LPSPI0->RDR;

        /* Clear RDF flag */
        LPSPI0->SR |= LPSPI_SR_RDF_MASK;

        /* Callback */
        LPSPI0_RxCallback(spi_rx_data);
    }
}

void LPSPI0_RxCallback(uint8_t data)
{
    (void)data;
}



