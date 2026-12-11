# SPDX-License-Identifier: GPL-2.0

obj-$(CONFIG_EXYNOS_ASV_ARM)	+= exynos5422-asv.o
obj-$(CONFIG_EXYNOS_CHIPID)	+= exynos_chipid.o
exynos_chipid-y			+= exynos-chipid.o exynos-asv.o

obj-$(CONFIG_EXYNOS_USI)	+= exynos-usi.o

obj-$(CONFIG_EXYNOS_PMU)	+= exynos-pmu.o

obj-$(CONFIG_EXYNOS_PMU_ARM_DRIVERS)	+= exynos3250-pmu.o exynos4-pmu.o \
					exynos5250-pmu.o exynos5420-pmu.o
obj-$(CONFIG_EXYNOS_PM_DOMAINS) += pm_domains.o
obj-$(CONFIG_EXYNOS_REGULATOR_COUPLER) += exynos-regulator-coupler.o

obj-$(CONFIG_SAMSUNG_PM_CHECK)	+= s3c-pm-check.o
obj-$(CONFIG_SAMSUNG_PM_DEBUG)	+= s3c-pm-debug.o

# Exynos 850 / S5E3830 downstream (A21s NonGKI bringup)
obj-$(CONFIG_ARCH_EXYNOS)		+= exynos-smc.o

obj-$(CONFIG_EXYNOS_CHIPID_V2)		+= exynos-chipid_v2.o
obj-$(CONFIG_EXYNOS_REBOOT)		+= exynos-reboot.o
obj-$(CONFIG_EXYNOS_PM)			+= exynos-pm.o
obj-$(CONFIG_EXYNOS_PD)			+= exynos-pd.o # exynos-pd-dbg.o (WIP: 6.1 pm_domain API)
obj-$(CONFIG_EXYNOS_CPU_PM)		+= exynos-cpupm.o
obj-$(CONFIG_EXYNOS_PM_PWRMODE)		+= exynos-powermode.o
obj-$(CONFIG_EXYNOS_CPUPM)		+= exynos-cpupm.o
obj-$(CONFIG_EXYNOS_ACPM)		+= acpm/
obj-$(CONFIG_EXYNOS_ACPM_MFD)		+= acpm/
obj-$(CONFIG_CAL_IF)			+= cal-if/
obj-$(CONFIG_ECT)			+= ect_parser.o
obj-$(CONFIG_EXYNOS_DVFS_MANAGER)	+= exynos-dm.o
obj-$(CONFIG_EXYNOS_MCINFO)		+= exynos-mcinfo.o
obj-$(CONFIG_EXYNOS_BCM_DBG)		+= exynos-bcm_dbg.o exynos-bcm_dbg-dt.o exynos-bcm_dbg-dump.o
obj-$(CONFIG_EXYNOS_PM_DVS)		+= exynos-pm-dvs.o
obj-$(CONFIG_EXYNOS_CONTENT_PATH_PROTECTION) += exynos-seclog.o
obj-$(CONFIG_EXYNOS_CPU_PERF)		+= exynos_cpu_perf/
obj-$(CONFIG_EXYNOS_RGT)		+= exynos-rgt.o
obj-$(CONFIG_EXYNOS_FLEXPMU_DBG)	+= exynos-flexpmu-dbg.o
obj-$(CONFIG_EXYNOS_PPMPU_FAIL_DETECTOR) += exynos-ppmpu.o
obj-$(CONFIG_EXYNOS_SDM)		+= exynos-sdm.o
obj-$(CONFIG_DEBUG_SNAPSHOT)		+= debug/
obj-$(CONFIG_EXYNOS_DEBUG_FREQ)		+= exynos_debug_freq.o
obj-$(CONFIG_EXYNOS_SSP)		+= exynos-ssp.o
obj-$(CONFIG_EXYNOS_OCP)		+= exynos-ocp.o
obj-$(CONFIG_EXYNOS_HIU)		+= exynos-hiu.o

# A21s 6.1 bringup compatibility glue
obj-$(CONFIG_ARCH_EXYNOS)		+= exynos-bringup-compat.o
obj-$(CONFIG_EXYNOS_EL3_MON)		+= exynos-el3_mon.o

# EXYNOS_PM_QOS
obj-$(CONFIG_EXYNOS_PM_QOS)	+= pm_qos/
# GNSS Interface Driver
obj-$(CONFIG_EXYNOS_GNSS_IF) += gnssif/

# CPIF
obj-$(CONFIG_EXYNOS_MODEM_IF) += cpif/
