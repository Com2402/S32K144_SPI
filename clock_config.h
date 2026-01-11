#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

#include "S32K144.h"


/* Enable clock cho PORT */
void CLOCK_EnablePort(uint32_t port_index);

/* Enable clock cho peripheral  */
void CLOCK_EnablePeripheral(uint32_t pcc_index, uint32_t pcs);

/* Reset peripheral qua PCC */
void CLOCK_ResetPeripheral(uint32_t pcc_index);

#endif /* CLOCK_CONFIG_H */
