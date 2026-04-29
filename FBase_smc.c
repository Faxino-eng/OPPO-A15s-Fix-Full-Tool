#include "FBase_smc.h"
#include "mt6765_drivers.h"

struct mt6765_smc_state {
	uint64_t last_error;
	uint64_t bl_initialized;
	uint64_t dapc_initialized;
	uint64_t md_base_addr;
	uint64_t ram_dump_addr;
	uint64_t kernel_boot_entry;
	uint64_t kernel_boot_arg1;
	uint64_t kernel_boot_arg2;
	uint64_t md_pos_addr;
	uint64_t md_pos_length;
	uint64_t md_pos_md_view_addr;
	uint64_t mcdi_args;
	uint64_t dcm_args;
	uint64_t spm_args;
	uint64_t crypto_engine_initialized;
	uint64_t sha256_initialized;
};

static struct mt6765_smc_state mt6765_state = {
	.last_error = SMC_RET_OK,
};

static uint64_t smc_ok(uint64_t value)
{
	mt6765_state.last_error = SMC_RET_OK;
	return value;
}

static uint64_t smc_error(uint64_t error)
{
	mt6765_state.last_error = error;
	return error;
}

static uint64_t smc_from_driver(int ret)
{
	switch (ret) {
	case MT6765_DRV_OK:
		return smc_ok(SMC_RET_OK);
	case MT6765_DRV_BAD_ARGS:
		return smc_error(SMC_RET_BAD_ARGS);
	case MT6765_DRV_NOT_SUPPORTED:
		return smc_error(SMC_RET_NOT_SUPPORTED);
	case MT6765_DRV_DENIED:
		return smc_error(SMC_RET_DENIED);
	default:
		return smc_error(SMC_RET_UNKNOWN);
	}
}

static uint64_t handle_bl_init(void)
{
	uint64_t ret = smc_from_driver(mt6765_bl_init());

	if (ret == SMC_RET_OK) {
		mt6765_state.bl_initialized = 1;
		return smc_ok(MT6765_TEE_MONITOR_VERSION);
	}

	return ret;
}

static uint64_t handle_dapc_init(void)
{
	uint64_t ret = smc_from_driver(mt6765_dapc_init());

	if (ret == SMC_RET_OK)
		mt6765_state.dapc_initialized = 1;

	return ret;
}

static uint64_t handle_crypto_sha256_init(void)
{
	uint64_t ret;

	if (!mt6765_state.crypto_engine_initialized)
		return smc_error(SMC_RET_BAD_ARGS);

	ret = smc_from_driver(mt6765_crypto_sha256_init());
	if (ret == SMC_RET_OK)
		mt6765_state.sha256_initialized = 1;

	return ret;
}

static uint64_t handle_get_rnd(void)
{
	uint64_t rnd = 0;
	uint64_t ret = smc_from_driver(mt6765_get_rnd(&rnd));

	if (ret != SMC_RET_OK)
		return ret;

	return smc_ok(rnd);
}

static uint64_t handle_efuse_read(uint64_t index)
{
	uint64_t value = 0;
	uint64_t ret = smc_from_driver(mt6765_efuse_read(index, &value));

	if (ret != SMC_RET_OK)
		return ret;

	return smc_ok(value);
}

uint64_t tee_dispatch(uint32_t cmd, uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
	switch (cmd) {
	case MTK_SIP_BL_INIT:
		return handle_bl_init();

	case MTK_SIP_LK_DAPC_INIT:
		return handle_dapc_init();

	case MTK_SIP_LK_MD_REG_WRITE:
		return smc_from_driver(mt6765_md_reg_write(arg1, arg2, arg3));

	case MTK_SIP_LK_RPMB_INIT:
		return smc_from_driver(mt6765_rpmb_init());

	case MTK_SIP_LK_RPMB_UNINIT:
		return smc_from_driver(mt6765_rpmb_uninit());

	case MTK_SIP_LK_RPMB_HMAC:
		return smc_from_driver(mt6765_rpmb_hmac(arg1, arg2, arg3));

	case MTK_SIP_LK_WDT:
		return smc_from_driver(mt6765_wdt(arg1, arg2, arg3));

	case MTK_SIP_LK_LASTBUS:
		return smc_ok(mt6765_lastbus());

	case MTK_SIP_LK_PLAT_DEBUG:
		return smc_from_driver(mt6765_plat_debug(arg1));

	case MTK_SIP_LK_LASTPC:
		return smc_ok(mt6765_lastpc(0));

	case MTK_SIP_LK_DUMP_ATF_LOG_INFO:
		return smc_from_driver(mt6765_dump_atf_log_info(arg1, arg2));

	case MTK_SIP_LK_CRYPTO_HW_ENGINE_INIT:
		if (smc_from_driver(mt6765_crypto_hw_engine_init()) != SMC_RET_OK)
			return mt6765_state.last_error;
		mt6765_state.crypto_engine_initialized = 1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_CRYPTO_HW_ENGINE_DISABLE:
		if (smc_from_driver(mt6765_crypto_hw_engine_disable()) != SMC_RET_OK)
			return mt6765_state.last_error;
		mt6765_state.crypto_engine_initialized = 0;
		mt6765_state.sha256_initialized = 0;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_CRYPTO_SHA256_INIT:
		return handle_crypto_sha256_init();

	case MTK_SIP_LK_CRYPTO_SHA256_PROCESS:
		if (!mt6765_state.sha256_initialized)
			return smc_error(SMC_RET_BAD_ARGS);
		return smc_from_driver(mt6765_crypto_sha256_process(arg1, arg2, arg3));

	case MTK_SIP_LK_CRYPTO_SHA256_DONE:
		if (!mt6765_state.sha256_initialized)
			return smc_error(SMC_RET_BAD_ARGS);
		mt6765_state.sha256_initialized = 0;
		return smc_from_driver(mt6765_crypto_sha256_done(arg1, arg2));

	case MTK_SIP_LK_GET_RND:
		return handle_get_rnd();

	case MTK_SIP_LK_AMMS_MD_BASE_ADDR_AARCH32:
		mt6765_state.md_base_addr = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_AMMS_GET_MD_BASE_ADDR_AARCH32:
		return smc_ok(mt6765_state.md_base_addr);

	case MTK_SIP_RAM_DUMP_ADDR:
		mt6765_state.ram_dump_addr = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_KERNEL_BOOT:
		mt6765_state.kernel_boot_entry = arg1;
		mt6765_state.kernel_boot_arg1 = arg2;
		mt6765_state.kernel_boot_arg2 = arg3;
		return smc_from_driver(mt6765_kernel_boot(arg1, arg2, arg3));

	case MTK_SIP_LK_LASTPC_FOR_BIG:
		return smc_ok(mt6765_lastpc(1));

	case MTK_SIP_LK_ROOT_OF_TRUST:
		return smc_from_driver(mt6765_root_of_trust(arg1, arg2));

	case MTK_SIP_LK_AMMS_MD_POS_ADDR_AARCH32:
		mt6765_state.md_pos_addr = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_AMMS_MD_POS_LENGTH_AARCH32:
		mt6765_state.md_pos_length = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_AMMS_GET_MD_POS_ADDR_AARCH32:
		return smc_ok(mt6765_state.md_pos_addr);

	case MTK_SIP_LK_AMMS_GET_MD_POS_LENGTH_AARCH32:
		return smc_ok(mt6765_state.md_pos_length);

	case MTK_SIP_LK_AMMS_MD_POS_MD_VIEW_ADDR_AARCH32:
		mt6765_state.md_pos_md_view_addr = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_LK_AMMS_GET_MD_POS_MD_VIEW_ADDR_AARCH32:
		return smc_ok(mt6765_state.md_pos_md_view_addr);

	case MTK_SIP_KERNEL_MCDI_ARGS:
		mt6765_state.mcdi_args = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_KERNEL_DCM:
		mt6765_state.dcm_args = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_KERNEL_SPM_ARGS:
		mt6765_state.spm_args = arg1;
		return smc_ok(SMC_RET_OK);

	case MTK_SIP_KERNEL_EMIMPU_SET:
		return smc_from_driver(mt6765_emimpu_set(arg1, arg2, arg3));

	case MTK_SIP_KERNEL_EMIMPU_CLEAR:
		return smc_from_driver(mt6765_emimpu_clear(arg1));

	case SMC_TEE_EFUSE_READ:
		return handle_efuse_read(arg1);

	case SMC_TEE_EFUSE_WRITE:
		return smc_from_driver(mt6765_efuse_write(arg1, arg2));

	case SMC_TEE_UART_INIT:
		return smc_from_driver(mt6765_uart_init(arg1));

	case SMC_TEE_UART_PUTC:
		return smc_from_driver(mt6765_uart_putc(arg1));

	case SMC_TEE_UART_WRITE:
		return smc_from_driver(mt6765_uart_write(arg1, arg2));

	case SMC_TEE_LCM_INIT:
		return smc_from_driver(mt6765_lcm_init(arg1));

	case SMC_TEE_LCM_BACKLIGHT:
		return smc_from_driver(mt6765_lcm_set_backlight(arg1));

	case SMC_TEE_LCM_DSI_WRITE:
		return smc_from_driver(mt6765_lcm_dsi_write(arg1, arg2));

	case SMC_TEE_VIDEO_INIT:
		return smc_from_driver(mt6765_video_init(arg1));

	case SMC_TEE_VIDEO_SET_FB:
		return smc_from_driver(mt6765_video_set_fb(arg1, arg2, arg3));

	case SMC_TEE_VIDEO_FLUSH:
		return smc_from_driver(mt6765_video_flush(arg1, arg2));

	case SMC_TEE_WIFI_POWER:
		return smc_from_driver(mt6765_wifi_power(arg1));

	case SMC_TEE_BT_POWER:
		return smc_from_driver(mt6765_bt_power(arg1));

	case SMC_TEE_SPM_OP:
		return smc_from_driver(mt6765_spm_op(arg1, arg2, arg3));

	case SMC_TEE_SPMFW_LOAD:
		return smc_from_driver(mt6765_spmfw_load(arg1, arg2));

	case SMC_TEE_SEJ_OP:
		return smc_from_driver(mt6765_sej_op(arg1, arg2, arg3));

	case SMC_TEE_DXCC_OP:
		return smc_from_driver(mt6765_dxcc_op(arg1, arg2, arg3));

	case SMC_TEE_KEYMASTER_HMAC:
		return smc_from_driver(mt6765_keymaster_hmac(arg1));

	case SMC_TEE_LAST_ERROR:
		return mt6765_state.last_error;

	case SMC_TEE_PING:
		return smc_ok(MT6765_TEE_MONITOR_MAGIC);

	case SMC_TEE_ADD:
		return smc_ok(arg1 + arg2);

	default:
		return smc_error(SMC_RET_UNKNOWN);
	}
}

uint64_t smc_chandler(uint64_t x0, uint64_t x1, uint64_t x2, uint64_t x3)
{
	return tee_dispatch((uint32_t)x0, x1, x2, x3);
}
