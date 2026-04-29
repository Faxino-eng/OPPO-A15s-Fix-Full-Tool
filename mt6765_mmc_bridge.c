#include "mt6765_drivers.h"
#include "drivers/mt_sd.h"
#include "drivers/mmc.h"

int mmc_rpmb_get_write_count(struct msdc_host *host, uint32_t *wc);

static struct msdc_host rpmb_host;
static int rpmb_ready;

static int rpmb_ensure_ready(void)
{
	int ret;

	if (rpmb_ready)
		return MT6765_DRV_OK;

	rpmb_host.id = 0;
	rpmb_host.base = 0x11230000;
	mmc_host_init(&rpmb_host);

	ret = mmc_init(&rpmb_host);
	if (ret)
		return MT6765_DRV_UNKNOWN;

	rpmb_ready = 1;
	return MT6765_DRV_OK;
}

int mt6765_rpmb_init(void)
{
	return rpmb_ensure_ready();
}

int mt6765_rpmb_uninit(void)
{
	rpmb_ready = 0;
	return MT6765_DRV_OK;
}

int mt6765_rpmb_hmac(uint64_t op, uint64_t arg, uint64_t buf_pa)
{
	int ret;

	ret = rpmb_ensure_ready();
	if (ret)
		return ret;

	switch (op) {
	case MT6765_RPMB_OP_READ:
		if (!buf_pa)
			return MT6765_DRV_BAD_ARGS;
		ret = mmc_rpmb_read(&rpmb_host, (uint16_t)arg, (void *)(uintptr_t)buf_pa);
		return ret ? MT6765_DRV_UNKNOWN : MT6765_DRV_OK;

	case MT6765_RPMB_OP_WRITE_COUNTER:
		if (!buf_pa)
			return MT6765_DRV_BAD_ARGS;
		ret = mmc_rpmb_get_write_count(&rpmb_host, (uint32_t *)(uintptr_t)buf_pa);
		return ret ? MT6765_DRV_UNKNOWN : MT6765_DRV_OK;

	case MT6765_RPMB_OP_WRITE_PROTECTED:
		/*
		 * The bundled MMC code can calculate RPMB MACs, but this monitor
		 * does not own the device RPMB key. Keep writes disabled until a
		 * board-specific key provider is added outside this generic bridge.
		 */
		return MT6765_DRV_DENIED;

	default:
		return MT6765_DRV_BAD_ARGS;
	}
}
