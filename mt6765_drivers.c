#include "mt6765_drivers.h"

#define WEAK __attribute__((weak))

/*
 * Board-specific code can override these weak hooks with real MT6765 LK/ATF
 * drivers. The defaults are intentionally conservative: no secret material,
 * no arbitrary MMIO writes, and no security policy changes.
 */

WEAK int mt6765_bl_init(void)
{
	return MT6765_DRV_OK;
}

WEAK int mt6765_dapc_init(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_md_reg_write(uint64_t reg, uint64_t value, uint64_t mask)
{
	(void)reg;
	(void)value;
	(void)mask;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_rpmb_init(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_rpmb_uninit(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_rpmb_hmac(uint64_t frames_pa, uint64_t frame_count, uint64_t mac_pa)
{
	(void)frames_pa;
	(void)frame_count;
	(void)mac_pa;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_wdt(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
	(void)arg1;
	(void)arg2;
	(void)arg3;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK uint64_t mt6765_lastbus(void)
{
	return 0;
}

WEAK uint64_t mt6765_lastpc(uint64_t cpu)
{
	(void)cpu;
	return 0;
}

WEAK int mt6765_plat_debug(uint64_t flags)
{
	(void)flags;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_dump_atf_log_info(uint64_t out_pa, uint64_t out_len)
{
	(void)out_pa;
	(void)out_len;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_crypto_hw_engine_init(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_crypto_hw_engine_disable(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_crypto_sha256_init(void)
{
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_crypto_sha256_process(uint64_t data_pa, uint64_t data_len, uint64_t state_pa)
{
	(void)data_pa;
	(void)data_len;
	(void)state_pa;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_crypto_sha256_done(uint64_t digest_pa, uint64_t state_pa)
{
	(void)digest_pa;
	(void)state_pa;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_get_rnd(uint64_t *out)
{
	if (!out)
		return MT6765_DRV_BAD_ARGS;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_root_of_trust(uint64_t out_pa, uint64_t out_len)
{
	(void)out_pa;
	(void)out_len;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_emimpu_set(uint64_t region, uint64_t start, uint64_t end)
{
	(void)region;
	(void)start;
	(void)end;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_emimpu_clear(uint64_t region)
{
	(void)region;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_kernel_boot(uint64_t entry, uint64_t arg1, uint64_t arg2)
{
	(void)entry;
	(void)arg1;
	(void)arg2;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_efuse_read(uint64_t index, uint64_t *out)
{
	(void)index;
	if (!out)
		return MT6765_DRV_BAD_ARGS;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_efuse_write(uint64_t index, uint64_t value)
{
	(void)index;
	(void)value;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_uart_init(uint64_t baud)
{
	(void)baud;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_uart_putc(uint64_t ch)
{
	(void)ch;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_uart_write(uint64_t buf_pa, uint64_t len)
{
	(void)buf_pa;
	(void)len;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_lcm_init(uint64_t panel_id)
{
	(void)panel_id;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_lcm_set_backlight(uint64_t level)
{
	(void)level;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_lcm_dsi_write(uint64_t cmd_pa, uint64_t len)
{
	(void)cmd_pa;
	(void)len;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_video_init(uint64_t mode)
{
	(void)mode;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_video_set_fb(uint64_t fb_pa, uint64_t width, uint64_t height)
{
	(void)fb_pa;
	(void)width;
	(void)height;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_video_flush(uint64_t region_pa, uint64_t len)
{
	(void)region_pa;
	(void)len;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_wifi_power(uint64_t on)
{
	(void)on;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_bt_power(uint64_t on)
{
	(void)on;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_spm_op(uint64_t op, uint64_t arg1, uint64_t arg2)
{
	(void)op;
	(void)arg1;
	(void)arg2;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_spmfw_load(uint64_t fw_pa, uint64_t fw_len)
{
	(void)fw_pa;
	(void)fw_len;
	return MT6765_DRV_NOT_SUPPORTED;
}

WEAK int mt6765_sej_op(uint64_t op, uint64_t in_pa, uint64_t out_pa)
{
	(void)op;
	(void)in_pa;
	(void)out_pa;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_dxcc_op(uint64_t op, uint64_t in_pa, uint64_t out_pa)
{
	(void)op;
	(void)in_pa;
	(void)out_pa;
	return MT6765_DRV_DENIED;
}

WEAK int mt6765_keymaster_hmac(uint64_t desc_pa)
{
	(void)desc_pa;
	return MT6765_DRV_NOT_SUPPORTED;
}
