/* SPDX-License-Identifier: Apache-2.0 */
#ifndef __DAP_CONFIG_H__
#define __DAP_CONFIG_H__

#include <stdint.h>
#include <string.h>
#include "cmsis_compiler.h"
#include "hpm_gpio_drv.h"
#include "hpm_mchtmr_drv.h"
#include "hpm_soc.h"

// Bit-bang delay calibration used by HSLink-Lite.
#define CPU_CLOCK               36000000U
#define IO_PORT_WRITE_CYCLES    1U
#define DAP_SWD                 1
#define DAP_JTAG                1
#define DAP_CJTAG               1
#define DAP_JTAG_DEV_CNT        8U
#define DAP_DEFAULT_PORT        1U
#define DAP_DEFAULT_SWJ_CLOCK   1000000U
#define DAP_PACKET_SIZE         512U
#define DAP_PACKET_COUNT        8U
#define SWO_UART                0
#define SWO_MANCHESTER          0
#define SWO_STREAM              0
#define TIMESTAMP_CLOCK         24000000U
#define TIMESTAMP_GET()         ((uint32_t)mchtmr_get_count(HPM_MCHTMR))
#define DAP_UART                0
#define DAP_UART_USB_COM_PORT   1
#define TARGET_FIXED            0

extern char serial_number_dynamic[36];

__STATIC_INLINE uint8_t DAP_GetVendorString (char *str) {
  static const char name[] = "HPMicro";
  memcpy(str, name, sizeof(name));
  return sizeof(name);
}

__STATIC_INLINE uint8_t DAP_GetProductString (char *str) {
  static const char name[] = "HSLink-Lite";
  memcpy(str, name, sizeof(name));
  return sizeof(name);
}

__STATIC_INLINE uint8_t DAP_GetSerNumString (char *str) {
  strcpy(str, serial_number_dynamic);
  return (uint8_t)(strlen(str) + 1U);
}

__STATIC_INLINE uint8_t DAP_GetTargetDeviceVendorString (char *str) {
  (void)str;
  return 0U;
}

__STATIC_INLINE uint8_t DAP_GetTargetDeviceNameString (char *str) {
  (void)str;
  return 0U;
}

__STATIC_INLINE uint8_t DAP_GetTargetBoardVendorString (char *str) {
  (void)str;
  return 0U;
}

__STATIC_INLINE uint8_t DAP_GetTargetBoardNameString (char *str) {
  (void)str;
  return 0U;
}

__STATIC_INLINE uint8_t DAP_GetProductFirmwareVersionString (char *str) {
  (void)str;
  return 0U;
}


#define HSLINK_TCK              IOC_PAD_PB11
#define HSLINK_TMSC             IOC_PAD_PA29
#define HSLINK_TDI              IOC_PAD_PB13
#define HSLINK_TDO              IOC_PAD_PB12
#define HSLINK_nTRST            IOC_PAD_PB14
#define HSLINK_nRESET           IOC_PAD_PB15
#define HSLINK_DIR              IOC_PAD_PA30

void PORT_SWD_SETUP   (void);
void PORT_JTAG_SETUP  (void);
void PORT_CJTAG_SETUP (void);
void PORT_JTAG_FORMAT (uint32_t compact);
void PORT_OFF         (void);
void DAP_SETUP        (void);

__STATIC_FORCEINLINE void HSLINK_Write (uint32_t pin, uint32_t value) {
  gpio_write_pin(HPM_FGPIO, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin), value & 1U);
  __asm volatile ("fence io, io");
}

__STATIC_FORCEINLINE uint32_t HSLINK_Read (uint32_t pin) {
  uint32_t value = gpio_read_pin(HPM_FGPIO, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin));
  __asm volatile ("fence io, io");
  return value;
}

__STATIC_FORCEINLINE void HSLINK_Output (uint32_t pin) {
  gpio_set_pin_output(HPM_FGPIO, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin));
}

__STATIC_FORCEINLINE void HSLINK_Input (uint32_t pin) {
  gpio_set_pin_input(HPM_FGPIO, GPIO_GET_PORT_INDEX(pin), GPIO_GET_PIN_INDEX(pin));
}

#define PIN_SWCLK_TCK_IN()      HSLINK_Read(HSLINK_TCK)
#define PIN_SWCLK_TCK_SET()     HSLINK_Write(HSLINK_TCK, 1U)
#define PIN_SWCLK_TCK_CLR()     HSLINK_Write(HSLINK_TCK, 0U)
#define PIN_SWDIO_TMS_IN()      HSLINK_Read(HSLINK_TMSC)
#define PIN_SWDIO_TMS_SET()     HSLINK_Write(HSLINK_TMSC, 1U)
#define PIN_SWDIO_TMS_CLR()     HSLINK_Write(HSLINK_TMSC, 0U)
#define PIN_SWDIO_IN()          HSLINK_Read(HSLINK_TMSC)
#define PIN_SWDIO_OUT(bit)      HSLINK_Write(HSLINK_TMSC, bit)
#define PIN_TDI_IN()            HSLINK_Read(HSLINK_TDI)
#define PIN_TDI_OUT(bit)        HSLINK_Write(HSLINK_TDI, bit)
#define PIN_TDO_IN()            HSLINK_Read(HSLINK_TDO)
#define PIN_nTRST_IN()          HSLINK_Read(HSLINK_nTRST)
#define PIN_nTRST_OUT(bit)      HSLINK_Write(HSLINK_nTRST, bit)
#define PIN_nRESET_IN()         HSLINK_Read(HSLINK_nRESET)
#define PIN_nRESET_OUT(bit)     HSLINK_Write(HSLINK_nRESET, bit)

__STATIC_FORCEINLINE void PIN_SWDIO_OUT_ENABLE (void) {
  HSLINK_Write(HSLINK_DIR, 1U);
  HSLINK_Output(HSLINK_TMSC);
  __asm volatile ("fence io, io");
}

__STATIC_FORCEINLINE void PIN_SWDIO_OUT_DISABLE (void) {
  HSLINK_Write(HSLINK_DIR, 0U);
  HSLINK_Input(HSLINK_TMSC);
  __asm volatile ("fence io, io");
}

// Match the software delay used by the HPM5301 GPIO implementation.
__STATIC_FORCEINLINE void HSLINK_Delay (uint32_t delay) {
  volatile uint32_t count = delay;
  do {
    count--;
  } while (count);
}
#define PIN_DELAY_SLOW(delay)   HSLINK_Delay(delay)

#define LED_CONNECTED_OUT(bit)  ((void)(bit))
#define LED_RUNNING_OUT(bit)    ((void)(bit))
#define RESET_TARGET()          0U

#endif
