#ifndef MT6765_DRIVERS_H
#define MT6765_DRIVERS_H

#include <stdint.h>

#define MT6765_DRV_OK             0
#define MT6765_DRV_UNKNOWN       -1
#define MT6765_DRV_BAD_ARGS      -2
#define MT6765_DRV_NOT_SUPPORTED -3
#define MT6765_DRV_DENIED        -4

#define MT6765_RPMB_OP_READ            1
#define MT6765_RPMB_OP_WRITE_COUNTER   2
#define MT6765_RPMB_OP_WRITE_PROTECTED 3

#define MT6765_SEJ_OP_STATUS      0
#define MT6765_SEJ_OP_RNG         1
#define MT6765_SEJ_OP_DERIVE      2

#define MT6765_DXCC_OP_STATUS     0
#define MT6765_DXCC_OP_RNG        1
#define MT6765_DXCC_OP_DERIVE     2

struct mt6765_hmac_desc {
	uint64_t key_pa;
	uint64_t key_len;
	uint64_t data_pa;
	uint64_t data_len;
	uint64_t digest_pa;
};

int mt6765_bl_init(void);
int mt6765_dapc_init(void);
int mt6765_md_reg_write(uint64_t reg, uint64_t value, uint64_t mask);
int mt6765_rpmb_init(void);
int mt6765_rpmb_uninit(void);
int mt6765_rpmb_hmac(uint64_t frames_pa, uint64_t frame_count, uint64_t mac_pa);
int mt6765_wdt(uint64_t arg1, uint64_t arg2, uint64_t arg3);
uint64_t mt6765_lastbus(void);
uint64_t mt6765_lastpc(uint64_t cpu);
int mt6765_plat_debug(uint64_t flags);
int mt6765_dump_atf_log_info(uint64_t out_pa, uint64_t out_len);
int mt6765_crypto_hw_engine_init(void);
int mt6765_crypto_hw_engine_disable(void);
int mt6765_crypto_sha256_init(void);
int mt6765_crypto_sha256_process(uint64_t data_pa, uint64_t data_len, uint64_t state_pa);
int mt6765_crypto_sha256_done(uint64_t digest_pa, uint64_t state_pa);
int mt6765_get_rnd(uint64_t *out);
int mt6765_root_of_trust(uint64_t out_pa, uint64_t out_len);
int mt6765_emimpu_set(uint64_t region, uint64_t start, uint64_t end);
int mt6765_emimpu_clear(uint64_t region);
int mt6765_kernel_boot(uint64_t entry, uint64_t arg1, uint64_t arg2);
int mt6765_efuse_read(uint64_t index, uint64_t *out);
int mt6765_efuse_write(uint64_t index, uint64_t value);
int mt6765_uart_init(uint64_t baud);
int mt6765_uart_putc(uint64_t ch);
int mt6765_uart_write(uint64_t buf_pa, uint64_t len);
int mt6765_lcm_init(uint64_t panel_id);
int mt6765_lcm_set_backlight(uint64_t level);
int mt6765_lcm_dsi_write(uint64_t cmd_pa, uint64_t len);
int mt6765_video_init(uint64_t mode);
int mt6765_video_set_fb(uint64_t fb_pa, uint64_t width, uint64_t height);
int mt6765_video_flush(uint64_t region_pa, uint64_t len);
int mt6765_wifi_power(uint64_t on);
int mt6765_bt_power(uint64_t on);
int mt6765_spm_op(uint64_t op, uint64_t arg1, uint64_t arg2);
int mt6765_spmfw_load(uint64_t fw_pa, uint64_t fw_len);
int mt6765_sej_op(uint64_t op, uint64_t in_pa, uint64_t out_pa);
int mt6765_dxcc_op(uint64_t op, uint64_t in_pa, uint64_t out_pa);
int mt6765_keymaster_hmac(uint64_t desc_pa);

#endif
