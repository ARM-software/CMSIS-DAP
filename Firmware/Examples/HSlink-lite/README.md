# HSLink-Lite CMSIS-DAP example

The example runs CMSIS-DAP v2 on the HPM5301-based HSLink-Lite probe. It
supports SWD, conventional JTAG and the proposed cJTAG OScan1 profile. The
probe uses PB11 for TCKC and bidirectional PA29 for TMSC in OScan1 mode.
The example builds `JTAG_DP.c` for conventional JTAG and reuses the same
source with OScan1 pin operations in `CJTAG_DP.c`. Both formats are
available in the same firmware, with selection at the JTAG operation entry.

## Build

Use HPM SDK 1.13.0, its GNU RISC-V toolchain, CMake, Ninja and Python. Set
`HPM_SDK_BASE` and `GNURISCV_TOOLCHAIN_PATH` as for an HPM SDK application.
The example also uses the board support, USB transport and UART bridge from
[CherryDAP](https://github.com/cherry-embedded/CherryDAP). The build was
verified with CherryDAP commit `67fb4b5412772a6a435e5f02f694f1615f0b5030`.

From the root of this repository:

```powershell
git clone --recurse-submodules https://github.com/cherry-embedded/CherryDAP.git ../CherryDAP
git -C ../CherryDAP checkout 67fb4b5412772a6a435e5f02f694f1615f0b5030
git -C ../CherryDAP submodule update --init --recursive
$cherry = (Resolve-Path ../CherryDAP).Path
$build = 'E:/code_build/cmsis-dap-oscan1/hslink-lite'
cmake -S Firmware/Examples/HSlink-lite -B $build -G Ninja `
  "-DCHERRYDAP_ROOT=$cherry" -DHPM_BUILD_TYPE=flash_uf2
cmake --build $build
```

Use the existing checkout for `$cherry` if CherryDAP is already available.
With the HSLink-Lite probe in TinyUF2 mode, copy
`output/HSLink-Lite.uf2` from the build directory to the probe's UF2 drive.

## Debug over cJTAG

Use a host debugger that implements the proposed Format and Escape commands.
Select OScan1 with `DAP_JTAG_Format(1)` while disconnected, then use
`DAP_Connect(2)`. The host sends the target-specific activation sequence
before scanning. In the HPMicro OpenOCD prototype, select
`cmsis-dap cjtag_mode oscan1-hpmicro` before `init`.
