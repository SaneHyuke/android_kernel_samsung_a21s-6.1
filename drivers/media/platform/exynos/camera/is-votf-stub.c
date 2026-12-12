// SPDX-License-Identifier: GPL-2.0
/*
 * VOTF stubs for fimc-is when CONFIG_VIDEO_EXYNOS_CAMERA_POSTPROCESS_VOTF
 * is disabled. The camera-pp VOTF driver is not ported to 6.1 yet; these
 * stubs keep fimc-is linking. Calls return -ENODEV so VOTF-dependent
 * features simply fail at runtime.
 */

#include <linux/errno.h>
#include <linux/kernel.h>

#include "votf/camerapp-votf.h"

int votfitf_create_ring(void) { return -ENODEV; }
int votfitf_destroy_ring(void) { return -ENODEV; }
int votfitf_set_service_cfg(struct votf_info *vinfo, struct votf_service_cfg *cfg)
{
	return -ENODEV;
}
int votfitf_reset(struct votf_info *vinfo, int type) { return -ENODEV; }

int votfitf_set_flush(struct votf_info *vinfo) { return -ENODEV; }
int votfitf_set_crop_start(struct votf_info *vinfo, bool start) { return -ENODEV; }
int votfitf_get_crop_start(struct votf_info *vinfo) { return -ENODEV; }
int voifitf_set_crop_enable(struct votf_info *vinfo, bool enable) { return -ENODEV; }
int voifitf_get_crop_enable(struct votf_info *vinfo) { return -ENODEV; }

int votfitf_set_trs_lost_cfg(struct votf_info *vinfo, struct votf_lost_cfg *cfg)
{
	return -ENODEV;
}
int votfitf_set_first_token_size(struct votf_info *vinfo, u32 size) { return -ENODEV; }
int votfitf_set_token_size(struct votf_info *vinfo, u32 size) { return -ENODEV; }
int votfitf_set_frame_size(struct votf_info *vinfo, u32 size) { return -ENODEV; }

int votfitf_set_start(struct votf_info *vinfo) { return -ENODEV; }
int votfitf_set_finish(struct votf_info *vinfo) { return -ENODEV; }
int votfitf_set_threshold(struct votf_info *vinfo, bool high, u32 value) { return -ENODEV; }
u32 votfitf_get_threshold(struct votf_info *vinfo, bool high) { return 0; }
int votfitf_set_read_bytes(struct votf_info *vinfo, u32 bytes) { return -ENODEV; }
int votfitf_get_fullness(struct votf_info *vinfo) { return -ENODEV; }
u32 votfitf_get_busy(struct votf_info *vinfo) { return 0; }
int votfitf_set_irq_enable(struct votf_info *vinfo, enum votf_irq type) { return -ENODEV; }
int votfitf_set_irq_status(struct votf_info *vinfo, enum votf_irq type) { return -ENODEV; }
int votfitf_set_irq(struct votf_info *vinfo, enum votf_irq type) { return -ENODEV; }
int votfitf_set_irq_clear(struct votf_info *vinfo, enum votf_irq type) { return -ENODEV; }

void votf_init(void) {}
u32 get_offset(struct votf_info *vinfo, int c2s_tws, int c2s_trs, int c2a_tws, int c2a_trs)
{
	return 0;
}
void votf_sfr_dump(void) {}
