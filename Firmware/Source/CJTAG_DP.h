/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Project:      CMSIS-DAP Source
 * Title:        CJTAG_DP.h CMSIS-DAP cJTAG internal declarations
 *---------------------------------------------------------------------------*/

#ifndef CJTAG_DP_H_
#define CJTAG_DP_H_

#include "DAP.h"


#if (DAP_CJTAG != 0)

extern void     JTAG_Sequence_Dispatch   (uint32_t info,  const uint8_t *tdi,  uint8_t *tdo);
extern void     JTAG_IR_Dispatch         (uint32_t ir);
extern uint32_t JTAG_ReadIDCode_Dispatch (void);
extern void     JTAG_WriteAbort_Dispatch (uint32_t data);
extern uint8_t  JTAG_Transfer_Dispatch   (uint32_t request, uint32_t *data);

#endif  /* (DAP_CJTAG != 0) */

#endif  /* CJTAG_DP_H_ */
