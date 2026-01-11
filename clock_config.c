#include "clock_config.h"

void CLOCK_EnablePort(uint32_t port_index)
{
    PCC->PCCn[port_index] |= PCC_PCCn_CGC_MASK;
}

void CLOCK_EnablePeripheral(uint32_t pcc_index, uint32_t pcs)
{
    PCC->PCCn[pcc_index] =
        PCC_PCCn_PCS(pcs) |
        PCC_PCCn_CGC_MASK;
}

void CLOCK_ResetPeripheral(uint32_t pcc_index)
{
    PCC->PCCn[pcc_index] |= PCC_PCCn_PR_MASK;
    PCC->PCCn[pcc_index] &= ~PCC_PCCn_PR_MASK;
}
