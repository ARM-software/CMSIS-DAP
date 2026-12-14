/* SPDX-License-Identifier: Apache-2.0 */
/* Compiler definitions used by the CMSIS-DAP sources on the HPM5301. */
#ifndef HSLINK_CMSIS_COMPILER_H_
#define HSLINK_CMSIS_COMPILER_H_

#define __STATIC_INLINE         static inline
#define __STATIC_FORCEINLINE    static inline __attribute__((always_inline))
#define __WEAK                  __attribute__((weak))

#endif
