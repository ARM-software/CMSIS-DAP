/*
 * Copyright (c) 2025 runcheng,lu
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * Project:      CMSIS-DAP Source
 * Title:        CJTAG_DP.c CMSIS-DAP cJTAG DP I/O
 *---------------------------------------------------------------------------*/

#include "DAP_config.h"
#include "DAP.h"
#include "CJTAG_DP.h"


#if (DAP_CJTAG != 0)


__STATIC_FORCEINLINE void CJTAG_Delay (void) {
  PIN_DELAY_SLOW(DAP_Data.clock_delay);
}


// Called with TCKC low. One raw bit occupies one physical clock.
__STATIC_FORCEINLINE void CJTAG_ClockBit (void) {
  CJTAG_Delay();
  PIN_SWCLK_TCK_SET();
  CJTAG_Delay();
  PIN_SWCLK_TCK_CLR();
}


// Generate raw TMSC sequence
//   count:  sequence bit count
//   data:   pointer to sequence bit data
//   return: none
void CJTAG_RawSequence (uint32_t count, const uint8_t *data) {
  uint32_t i;

  PIN_SWCLK_TCK_CLR();

  for (i = 0U; i < count; i++) {
    PIN_SWDIO_OUT((data[i >> 3] >> (i & 7U)) & 1U);
    if (i == 0U) {
      PIN_SWDIO_OUT_ENABLE();
    }
    CJTAG_ClockBit();
  }
}


// Generate OScan1 cycle: nTDI, TMS, TDO (DLYC=0, SREDGE=0)
//   tms:    logical TMS value
//   tdi:    logical TDI value
//   return: captured TDO value
static uint32_t CJTAG_Cycle (uint32_t tms, uint32_t tdi) {
  uint32_t tdo;

  PIN_SWCLK_TCK_CLR();
  PIN_SWDIO_OUT(tdi ^ 1U);
  PIN_SWDIO_OUT_ENABLE();
  CJTAG_ClockBit();

  PIN_SWDIO_OUT(tms);
  CJTAG_Delay();
  PIN_SWDIO_OUT_DISABLE();                  /* Release TMSC before TCKC rises */
  PIN_SWCLK_TCK_SET();
  CJTAG_Delay();
  PIN_SWCLK_TCK_CLR();

  CJTAG_Delay();
  tdo = PIN_SWDIO_IN();
  PIN_SWCLK_TCK_SET();
  CJTAG_Delay();
  PIN_SWCLK_TCK_CLR();

  return (tdo);
}


// Generate escape transitions on TMSC while TCKC is high
//   edges:  number of TMSC transitions
//   return: none
void CJTAG_Escape (uint32_t edges) {
  uint32_t level;

  level = 0U;
  PIN_SWCLK_TCK_CLR();
  PIN_SWDIO_OUT(level);
  PIN_SWDIO_OUT_ENABLE();
  CJTAG_Delay();
  PIN_SWCLK_TCK_SET();
  do {
    CJTAG_Delay();
    CJTAG_Delay();
    level ^= 1U;
    PIN_SWDIO_OUT(level);
  } while (--edges);
  CJTAG_Delay();
  CJTAG_Delay();
  PIN_SWCLK_TCK_CLR();
}


static uint32_t jtag_tms;
static uint32_t jtag_tdi;
static uint32_t jtag_tdo;

// Instantiate the shared JTAG code with OScan1 pin operations. A falling
// logical clock generates the entire OScan1 cycle and latches TDO.
#undef  PIN_SWDIO_TMS_SET
#undef  PIN_SWDIO_TMS_CLR
#undef  PIN_TDI_OUT
#undef  PIN_TDO_IN
#undef  PIN_SWCLK_TCK_CLR
#undef  PIN_SWCLK_TCK_SET
#undef  PIN_DELAY_SLOW
#undef  PIN_DELAY_FAST
#define PIN_SWDIO_TMS_SET()      (jtag_tms = 1U)
#define PIN_SWDIO_TMS_CLR()      (jtag_tms = 0U)
#define PIN_TDI_OUT(bit)         (jtag_tdi = (bit) & 1U)
#define PIN_TDO_IN()             (jtag_tdo)
#define PIN_SWCLK_TCK_CLR()      (jtag_tdo = CJTAG_Cycle(jtag_tms, jtag_tdi))
#define PIN_SWCLK_TCK_SET()      ((void)0)
#define PIN_DELAY_SLOW(delay)    ((void)0)
#define PIN_DELAY_FAST()         ((void)0)

#define JTAG_Sequence    JTAG_Sequence_OScan1
#define JTAG_IR          JTAG_IR_OScan1
#define JTAG_ReadIDCode  JTAG_ReadIDCode_OScan1
#define JTAG_WriteAbort  JTAG_WriteAbort_OScan1
#define JTAG_Transfer    JTAG_Transfer_OScan1
#include "JTAG_DP.c"
#undef  JTAG_Sequence
#undef  JTAG_IR
#undef  JTAG_ReadIDCode
#undef  JTAG_WriteAbort
#undef  JTAG_Transfer


__STATIC_FORCEINLINE uint32_t JTAG_IsOScan1 (void) {
  return (DAP_Data.jtag_conf.format == DAP_JTAG_FORMAT_OSCAN1);
}


// JTAG operations select the scan format before generating clocks.
void JTAG_Sequence_Dispatch (uint32_t info, const uint8_t *tdi, uint8_t *tdo) {
  if (JTAG_IsOScan1()) {
    JTAG_Sequence_OScan1(info, tdi, tdo);
  } else {
    JTAG_Sequence(info, tdi, tdo);
  }
}


void JTAG_IR_Dispatch (uint32_t ir) {
  if (JTAG_IsOScan1()) {
    JTAG_IR_OScan1(ir);
  } else {
    JTAG_IR(ir);
  }
}


uint32_t JTAG_ReadIDCode_Dispatch (void) {
  if (JTAG_IsOScan1()) {
    return (JTAG_ReadIDCode_OScan1());
  }
  return (JTAG_ReadIDCode());
}


void JTAG_WriteAbort_Dispatch (uint32_t data) {
  if (JTAG_IsOScan1()) {
    JTAG_WriteAbort_OScan1(data);
  } else {
    JTAG_WriteAbort(data);
  }
}


uint8_t JTAG_Transfer_Dispatch (uint32_t request, uint32_t *data) {
  if (JTAG_IsOScan1()) {
    return (JTAG_Transfer_OScan1(request, data));
  }
  return (JTAG_Transfer(request, data));
}

#endif  /* (DAP_CJTAG != 0) */
