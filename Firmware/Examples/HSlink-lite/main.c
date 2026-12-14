/* SPDX-License-Identifier: Apache-2.0 */
#include <stdio.h>
#include "board.h"
#include "hpm_dma_mgr.h"
#include "hpm_romapi.h"
#include "dap_main.h"
#include "setting.h"
#include "usb2uart.h"

HSLink_Setting_t HSLink_Setting;                // Used by the board's USB-to-UART bridge

int main (void) {
  uint32_t i;

  board_init();
  board_init_usb(HPM_USB0);
  intc_set_irq_priority(IRQn_USB0, 3);
  dma_mgr_init();
  uartx_preinit();

  // HPM5301 OTP shadow words 88..91 contain the chip UUID.
  for (i = 0U; i < 4U; i++) {
    snprintf(&serial_number_dynamic[8U * i], 9U, "%08lX",
             (unsigned long)ROM_API_TABLE_ROOT->otp_driver_if->read_from_shadow(88U + i));
  }
  chry_dap_init(0, HPM_USB0_BASE);
  for (;;) {
    chry_dap_handle();
    chry_dap_usb2uart_handle();
  }
}
