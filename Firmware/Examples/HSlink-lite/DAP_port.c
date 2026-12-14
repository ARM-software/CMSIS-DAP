/* SPDX-License-Identifier: Apache-2.0 */
#include "DAP_config.h"
#include "hpm_gpiom_drv.h"

static void PinConfig (uint32_t pin, uint32_t pad) {
  HPM_IOC->PAD[pin].FUNC_CTL = IOC_PAD_FUNC_CTL_ALT_SELECT_SET(0);
  HPM_IOC->PAD[pin].PAD_CTL = pad;
  gpiom_set_pin_controller(HPM_GPIOM, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin),
                           gpiom_core0_fast);
  gpiom_enable_pin_visibility(HPM_GPIOM, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin),
                              gpiom_core0_fast);
}

#define PAD_INPUT   IOC_PAD_PAD_CTL_PRS_SET(2)
#define PAD_PULLUP  (PAD_INPUT | IOC_PAD_PAD_CTL_PE_SET(1) | IOC_PAD_PAD_CTL_PS_SET(1) | IOC_PAD_PAD_CTL_SPD_SET(3))

void PORT_OFF (void) {
  static const uint32_t pins[] = {
    HSLINK_TCK, HSLINK_TMSC, HSLINK_TDI, HSLINK_TDO, HSLINK_nTRST, HSLINK_nRESET
  };
  uint32_t i;

  PIN_SWDIO_OUT_DISABLE();
  for (i = 0U; i < sizeof(pins)/sizeof(pins[0]); i++) {
    HSLINK_Input(pins[i]);
    PinConfig(pins[i], PAD_INPUT);
  }
}

void DAP_SETUP (void) {
  PinConfig(HSLINK_DIR, PAD_INPUT);
  HSLINK_Write(HSLINK_DIR, 0U);
  HSLINK_Output(HSLINK_DIR);
  PORT_OFF();
}

static void PortSetup (uint32_t clock) {
  PinConfig(HSLINK_TCK, PAD_PULLUP);
  PinConfig(HSLINK_TMSC, PAD_PULLUP);
  PinConfig(HSLINK_nRESET, PAD_PULLUP | IOC_PAD_PAD_CTL_OD_SET(1));
  HSLINK_Write(HSLINK_TCK, clock);
  HSLINK_Output(HSLINK_TCK);
  PIN_nRESET_OUT(1U);
  HSLINK_Output(HSLINK_nRESET);
  PIN_SWDIO_OUT(1U);
  PIN_SWDIO_OUT_ENABLE();
}

// Change ownership of the dedicated JTAG pins without clocking the target.
void PORT_JTAG_FORMAT (uint32_t compact) {
  HSLINK_Input(HSLINK_TDO);
  if (compact != 0U) {
    HSLINK_Input(HSLINK_TDI);
    HSLINK_Input(HSLINK_nTRST);
    PinConfig(HSLINK_TDI, PAD_INPUT);
    PinConfig(HSLINK_TDO, PAD_INPUT);
    PinConfig(HSLINK_nTRST, PAD_INPUT);
    HPM_IOC->PAD[HSLINK_TMSC].PAD_CTL = (PAD_PULLUP & ~IOC_PAD_PAD_CTL_PE_MASK) | IOC_PAD_PAD_CTL_KE_SET(1);
  } else {
    PinConfig(HSLINK_TDI, PAD_PULLUP);
    PinConfig(HSLINK_TDO, PAD_PULLUP);
    PinConfig(HSLINK_nTRST, PAD_PULLUP | IOC_PAD_PAD_CTL_OD_SET(1));
    PIN_TDI_OUT(1U);
    HSLINK_Output(HSLINK_TDI);
    PIN_nTRST_OUT(1U);
    HSLINK_Output(HSLINK_nTRST);
    HPM_IOC->PAD[HSLINK_TMSC].PAD_CTL = PAD_PULLUP;
  }
  PIN_SWDIO_OUT_ENABLE();
}

void PORT_SWD_SETUP (void) {
  PORT_OFF();
  PortSetup(1U);
}

void PORT_JTAG_SETUP (void) {
  PortSetup(1U);
  PORT_JTAG_FORMAT(0U);
}

void PORT_CJTAG_SETUP (void) {
  PortSetup(0U);
  PORT_JTAG_FORMAT(1U);
}
