# SPDX-License-Identifier: Apache-2.0
cmake_minimum_required(VERSION 3.13)

set(CHERRYDAP_ROOT "" CACHE PATH "CherryDAP checkout with the HSLink-Lite board and USB transport")
set(hslink "${CHERRYDAP_ROOT}/projects/HSLink-Lite")
if(NOT EXISTS "${hslink}/boards/hslinklite/hslinklite.yaml")
  message(FATAL_ERROR "Set CHERRYDAP_ROOT to the CherryDAP checkout (see README.md)")
endif()
if(NOT EXISTS "${CHERRYDAP_ROOT}/CherryUSB/core/usbd_core.c" OR
   NOT EXISTS "${CHERRYDAP_ROOT}/CherryRB/chry_ringbuffer.c")
  message(FATAL_ERROR "Initialize the CherryDAP submodules (see README.md)")
endif()

set(APP_NAME HSLink-Lite)
set(BOARD hslinklite)
set(BOARD_SEARCH_PATH ${hslink}/boards)
set(CONFIG_USB_DEVICE 1)
set(CONFIG_DMA_MGR 1)
find_package(hpm-sdk REQUIRED HINTS $ENV{HPM_SDK_BASE})
project(HSLink-Lite)

get_filename_component(firmware "${CMAKE_CURRENT_LIST_DIR}/../.." ABSOLUTE)
set(cherryusb ${CHERRYDAP_ROOT}/CherryUSB)
sdk_inc(.)
sdk_inc(${firmware}/Include)
sdk_app_src(main.c)
sdk_app_src(DAP_port.c)
sdk_app_src(${firmware}/Source/DAP.c)
sdk_app_src(${firmware}/Source/SW_DP.c)
sdk_app_src(${firmware}/Source/JTAG_DP.c)
sdk_app_src(${firmware}/Source/CJTAG_DP.c)

# Reuse the board's USB descriptors, bulk endpoint queues and CDC bridge.
sdk_inc(${CHERRYDAP_ROOT})
sdk_inc(${CHERRYDAP_ROOT}/CherryRB)
sdk_inc(${hslink})
sdk_inc(${hslink}/USB2UART)
sdk_inc(${cherryusb}/common)
sdk_inc(${cherryusb}/core)
sdk_inc(${cherryusb}/class/cdc)
sdk_inc(${cherryusb}/class/hid)
sdk_inc(${cherryusb}/class/msc)
sdk_src(${cherryusb}/core/usbd_core.c)
sdk_src(${cherryusb}/port/hpm/usb_dc_hpm.c)
sdk_src(${cherryusb}/class/cdc/usbd_cdc_acm.c)
sdk_src(${CHERRYDAP_ROOT}/CherryRB/chry_ringbuffer.c)
sdk_app_src(${CHERRYDAP_ROOT}/dap_main.c)
sdk_app_src(${hslink}/USB2UART/usb2uart.c)
sdk_compile_definitions(-DUSE_NONVECTOR_MODE=1 -DDISABLE_IRQ_PREEMPTIVE=1)
sdk_compile_definitions(-DCONFIG_BUILD_VERSION="CMSIS-DAP")
sdk_compile_options(-O3)

if(HPM_BUILD_TYPE STREQUAL "flash_uf2")
  add_custom_command(TARGET ${APP_ELF_NAME} POST_BUILD
    COMMAND "${python_exec}" "${hslink}/boot/tinyuf2/uf2conv.py" -f 0x0A4D5048
            -b 0x80020000 -c "${CMAKE_BINARY_DIR}/output/${APP_BIN_NAME}"
            -o "${CMAKE_BINARY_DIR}/output/${APP_NAME}.uf2"
    VERBATIM)
endif()
