#ifndef FBASE_SMC_H
#define FBASE_SMC_H

#include <stdint.h>
#include "plat_smc_id_table.h"

#define SMC_TEE_VERSION     MTK_SIP_BL_INIT
#define SMC_TEE_LAST_ERROR  0xC200FF00u
#define SMC_TEE_PING        0xC200FF01u
#define SMC_TEE_ADD         0xC200FF02u

#define SMC_TEE_EFUSE_READ      0xC200FE00u
#define SMC_TEE_EFUSE_WRITE     0xC200FE01u
#define SMC_TEE_UART_INIT       0xC200FE10u
#define SMC_TEE_UART_PUTC       0xC200FE11u
#define SMC_TEE_UART_WRITE      0xC200FE12u
#define SMC_TEE_LCM_INIT        0xC200FE20u
#define SMC_TEE_LCM_BACKLIGHT   0xC200FE21u
#define SMC_TEE_LCM_DSI_WRITE   0xC200FE22u
#define SMC_TEE_VIDEO_INIT      0xC200FE30u
#define SMC_TEE_VIDEO_SET_FB    0xC200FE31u
#define SMC_TEE_VIDEO_FLUSH     0xC200FE32u
#define SMC_TEE_WIFI_POWER      0xC200FE40u
#define SMC_TEE_BT_POWER        0xC200FE41u
#define SMC_TEE_SPM_OP          0xC200FE50u
#define SMC_TEE_SPMFW_LOAD      0xC200FE51u
#define SMC_TEE_SEJ_OP          0xC200FE60u
#define SMC_TEE_DXCC_OP         0xC200FE61u
#define SMC_TEE_KEYMASTER_HMAC  0xC200FE62u

#define MT6765_TEE_MONITOR_VERSION 0x00010000u
#define MT6765_TEE_MONITOR_MAGIC   0x4D543635u

#define SMC_RET_OK          0x00000000u
#define SMC_RET_UNKNOWN     0xffffffffu
#define SMC_RET_BAD_ARGS    0xfffffffeu
#define SMC_RET_NOT_SUPPORTED 0xfffffffdu
#define SMC_RET_DENIED      0xfffffffcu

#define SMC_TEE_VERSION_VALUE MT6765_TEE_MONITOR_VERSION
#define SMC_TEE_PING_VALUE    MT6765_TEE_MONITOR_MAGIC

uint64_t smc_chandler(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3);
uint64_t tee_dispatch(uint32_t cmd, uint64_t arg1, uint64_t arg2, uint64_t arg3);

#endif
