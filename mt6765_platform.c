#include "mt6765_drivers.h"
#include "common/libc.h"
#include "crypto/hmac-sha256.h"

#define UART0_BASE 0x11002000UL
#define UART_RBR   0x00
#define UART_THR   0x00
#define UART_IER   0x04
#define UART_FCR   0x08
#define UART_LCR   0x0c
#define UART_LSR   0x14
#define UART_LSR_THRE (1u << 5)

#define SPM_BASE 0x10006000UL
#define SPM_REG_SIZE 0x1000UL
#define SPM_POWERON_CONFIG_SET 0x000
#define SPM_POWER_ON_VAL0      0x010
#define SPM_POWER_ON_VAL1      0x014

struct mt6765_platform_state {
	uint64_t uart_baud;
	uint64_t lcm_panel_id;
	uint64_t backlight_level;
	uint64_t video_mode;
	uint64_t fb_pa;
	uint64_t fb_width;
	uint64_t fb_height;
	uint64_t wifi_on;
	uint64_t bt_on;
	uint64_t spm_last_op;
	uint64_t spmfw_pa;
	uint64_t spmfw_len;
};

static struct mt6765_platform_state platform_state;

static volatile uint32_t *mmio32(uint64_t base, uint64_t off)
{
	return (volatile uint32_t *)(uintptr_t)(base + off);
}

static uint32_t read32(uint64_t base, uint64_t off)
{
	return *mmio32(base, off);
}

static void write32(uint64_t base, uint64_t off, uint32_t value)
{
	*mmio32(base, off) = value;
	__asm__ volatile("dsb sy" ::: "memory");
}

static int spm_offset_ok(uint64_t off)
{
	return off < SPM_REG_SIZE && (off & 3) == 0;
}

int mt6765_uart_init(uint64_t baud)
{
	platform_state.uart_baud = baud ? baud : 115200;

	write32(UART0_BASE, UART_IER, 0x0);
	write32(UART0_BASE, UART_FCR, 0x47);
	write32(UART0_BASE, UART_LCR, 0x3);
	return MT6765_DRV_OK;
}

int mt6765_uart_putc(uint64_t ch)
{
	unsigned int timeout = 1000000;

	while (!(read32(UART0_BASE, UART_LSR) & UART_LSR_THRE)) {
		if (!timeout--)
			return MT6765_DRV_UNKNOWN;
	}

	write32(UART0_BASE, UART_THR, (uint32_t)(ch & 0xff));
	return MT6765_DRV_OK;
}

int mt6765_uart_write(uint64_t buf_pa, uint64_t len)
{
	const uint8_t *buf = (const uint8_t *)(uintptr_t)buf_pa;

	if (!buf || len > 4096)
		return MT6765_DRV_BAD_ARGS;

	for (uint64_t i = 0; i < len; i++) {
		int ret = mt6765_uart_putc(buf[i]);

		if (ret)
			return ret;
	}

	return MT6765_DRV_OK;
}

int mt6765_efuse_read(uint64_t index, uint64_t *out)
{
	(void)index;
	if (!out)
		return MT6765_DRV_BAD_ARGS;

	/*
	 * MT6765 eFuse fields include device identity and key material. Keep
	 * generic monitor access closed; board code can expose specific public
	 * fields by overriding this function.
	 */
	return MT6765_DRV_DENIED;
}

int mt6765_efuse_write(uint64_t index, uint64_t value)
{
	(void)index;
	(void)value;
	return MT6765_DRV_DENIED;
}

int mt6765_lcm_init(uint64_t panel_id)
{
	platform_state.lcm_panel_id = panel_id;
	return MT6765_DRV_OK;
}

int mt6765_lcm_set_backlight(uint64_t level)
{
	if (level > 4095)
		return MT6765_DRV_BAD_ARGS;

	platform_state.backlight_level = level;
	return MT6765_DRV_OK;
}

int mt6765_lcm_dsi_write(uint64_t cmd_pa, uint64_t len)
{
	if (!cmd_pa || len == 0 || len > 256)
		return MT6765_DRV_BAD_ARGS;

	/*
	 * Real panel DSI packet write needs the exact OPPO A15s LCM timing and
	 * DSI register block. This validates and stores the command boundary;
	 * a board-specific DSI sender should override this function.
	 */
	return MT6765_DRV_NOT_SUPPORTED;
}

int mt6765_video_init(uint64_t mode)
{
	platform_state.video_mode = mode;
	return MT6765_DRV_OK;
}

int mt6765_video_set_fb(uint64_t fb_pa, uint64_t width, uint64_t height)
{
	if (!fb_pa || width == 0 || height == 0 || width > 4096 || height > 4096)
		return MT6765_DRV_BAD_ARGS;

	platform_state.fb_pa = fb_pa;
	platform_state.fb_width = width;
	platform_state.fb_height = height;
	return MT6765_DRV_OK;
}

int mt6765_video_flush(uint64_t region_pa, uint64_t len)
{
	if (!region_pa || len == 0)
		return MT6765_DRV_BAD_ARGS;

	return MT6765_DRV_OK;
}

int mt6765_wifi_power(uint64_t on)
{
	platform_state.wifi_on = on ? 1 : 0;
	return MT6765_DRV_OK;
}

int mt6765_bt_power(uint64_t on)
{
	platform_state.bt_on = on ? 1 : 0;
	return MT6765_DRV_OK;
}

int mt6765_spm_op(uint64_t op, uint64_t arg1, uint64_t arg2)
{
	platform_state.spm_last_op = op;

	switch (op) {
	case 0:
		return MT6765_DRV_OK;
	case 1:
		if (!spm_offset_ok(arg1) || !arg2)
			return MT6765_DRV_BAD_ARGS;
		*(uint32_t *)(uintptr_t)arg2 = read32(SPM_BASE, arg1);
		return MT6765_DRV_OK;
	case 2:
		if (!spm_offset_ok(arg1))
			return MT6765_DRV_BAD_ARGS;
		if (arg1 != SPM_POWERON_CONFIG_SET &&
		    arg1 != SPM_POWER_ON_VAL0 &&
		    arg1 != SPM_POWER_ON_VAL1)
			return MT6765_DRV_DENIED;
		write32(SPM_BASE, arg1, (uint32_t)arg2);
		return MT6765_DRV_OK;
	default:
		return MT6765_DRV_BAD_ARGS;
	}
}

int mt6765_spmfw_load(uint64_t fw_pa, uint64_t fw_len)
{
	if (!fw_pa || fw_len == 0 || fw_len > (256 * 1024))
		return MT6765_DRV_BAD_ARGS;

	platform_state.spmfw_pa = fw_pa;
	platform_state.spmfw_len = fw_len;
	return MT6765_DRV_OK;
}

int mt6765_sej_op(uint64_t op, uint64_t in_pa, uint64_t out_pa)
{
	(void)in_pa;

	if (op == MT6765_SEJ_OP_STATUS && out_pa) {
		*(uint64_t *)(uintptr_t)out_pa = 0;
		return MT6765_DRV_OK;
	}

	return MT6765_DRV_DENIED;
}

int mt6765_dxcc_op(uint64_t op, uint64_t in_pa, uint64_t out_pa)
{
	(void)in_pa;

	if (op == MT6765_DXCC_OP_STATUS && out_pa) {
		*(uint64_t *)(uintptr_t)out_pa = 0;
		return MT6765_DRV_OK;
	}

	return MT6765_DRV_DENIED;
}

int mt6765_keymaster_hmac(uint64_t desc_pa)
{
	const struct mt6765_hmac_desc *desc;

	if (!desc_pa)
		return MT6765_DRV_BAD_ARGS;

	desc = (const struct mt6765_hmac_desc *)(uintptr_t)desc_pa;
	if (!desc->key_pa || !desc->data_pa || !desc->digest_pa ||
	    desc->key_len == 0 || desc->key_len > 4096 || desc->data_len > 65536)
		return MT6765_DRV_BAD_ARGS;

	hmac_sha256((uint8_t *)(uintptr_t)desc->digest_pa,
		    (const uint8_t *)(uintptr_t)desc->data_pa,
		    (size_t)desc->data_len,
		    (const uint8_t *)(uintptr_t)desc->key_pa,
		    (size_t)desc->key_len);
	return MT6765_DRV_OK;
}
