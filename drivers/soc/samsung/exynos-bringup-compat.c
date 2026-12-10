// SPDX-License-Identifier: GPL-2.0
/*
 * Exynos 850 / S5E3830 (Galaxy A21s) NonGKI 6.1 bringup compatibility shims.
 *
 * The downstream 4.19 Samsung drivers reference symbols that upstream 6.1
 * either removed or reimplemented under different names. Provide the small
 * glue here instead of patching each call site.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/soc/samsung/exynos-soc.h>
#include <linux/soc/samsung/exynos-pmu.h>
#include <linux/iommu.h>
#include <linux/fs.h>

#include "../../iommu/exynos-iommu-log.h"

extern void pmu_raw_writel(u32 val, u32 offset);
extern u32 pmu_raw_readl(u32 offset);

struct exynos_chipid_info exynos_soc_info;

int exynos_pmu_read(unsigned int offset, unsigned int *val)
{
	*val = pmu_raw_readl(offset);
	return 0;
}

int exynos_pmu_write(unsigned int offset, unsigned int val)
{
	pmu_raw_writel(val, offset);
	return 0;
}

int exynos_pmu_update(unsigned int offset, unsigned int mask, unsigned int val)
{
	unsigned int tmp = pmu_raw_readl(offset);

	tmp &= ~mask;
	tmp |= (val & mask);
	pmu_raw_writel(tmp, offset);
	return 0;
}


/*
 * Downstream Samsung memsize bookkeeping (mm/memblock.c in 4.19).
 * 6.1 bringup: no-op stub until the memsize feature is ported.
 */
void free_memsize_reserved(phys_addr_t free_base, phys_addr_t free_size)
{
}

/* sec_debug hook used by dsim (downstream drivers/samsung/debug). */
/* Real behaviour of the downstream sec_debug mode helper: the upload mode
 * is forced by the "androidboot.force_upload=" kernel cmdline.
 */
static int secdbg_force_upload;

static int __init secdbg_mode_force_upload(char *str)
{
	unsigned long val = memparse(str, &str);

	if (!val) {
		pr_err("%s: disabled (%lx)\n", __func__, val);
		secdbg_force_upload = 0;
		return 1;
	}

	pr_err("%s: enabled (%lx)\n", __func__, val);
	secdbg_force_upload = 1;
	return 1;
}
__setup("androidboot.force_upload=", secdbg_mode_force_upload);

int secdbg_mode_enter_upload(void)
{
	return secdbg_force_upload;
}

