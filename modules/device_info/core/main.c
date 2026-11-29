// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025-2026 fei_cong(https://github.com/feicong/feicong-course)
 */
#define pr_fmt(fmt) "cdh_device_info: " fmt

#include <generated/utsrelease.h>
#include <linux/module.h>

#include "cdh_device_info.h"

#define CDH_GKI_ABI_RELEASE UTS_RELEASE

static char cdh_gki_abi_release[65] = CDH_GKI_ABI_RELEASE;

module_param_string(gki_abi_release, cdh_gki_abi_release, sizeof(cdh_gki_abi_release), 0444);
MODULE_PARM_DESC(gki_abi_release, "GKI release required by this loaded  device info module");

static int __init cdh_device_info_init(void)
{
	int ret;

	/*
	 * 初始化顺序与回滚对称；cdh_cpu_display_init() 在 GKI >= 6.6 上会注册不可注销的
	 * restricted vendor hook（android_rvh_cpuinfo_c_show / cpu_capacity_show），
	 * 若其后任意子模块返回错误，内核 do_init_module() 会无视 __module_get 直接释放
	 * 模块内存，留下悬空 tracepoint 指针并触发 kCFI Oops。因此必须将 cdh_cpu_display_init()
	 * 置于所有可失败子模块之后（最后一步）执行。
	 */
	ret = cdh_uts_init();
	if (ret)
		return ret;

	ret = cdh_meminfo_init();
	if (ret) {
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_cpu_topology_init();
	if (ret) {
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_cpu_midr_sysfs_init();
	if (ret) {
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_cpu_cache_sysfs_init();
	if (ret) {
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_cpufreq_sysfs_init();
	if (ret) {
		cdh_cpu_cache_sysfs_exit();
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_time_uptime_init();
	if (ret) {
		cdh_cpufreq_sysfs_exit();
		cdh_cpu_cache_sysfs_exit();
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_thermal_sysfs_init();
	if (ret) {
		cdh_time_uptime_exit();
		cdh_cpufreq_sysfs_exit();
		cdh_cpu_cache_sysfs_exit();
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_ethtool_init();
	if (ret) {
		cdh_thermal_sysfs_exit();
		cdh_time_uptime_exit();
		cdh_cpufreq_sysfs_exit();
		cdh_cpu_cache_sysfs_exit();
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	ret = cdh_cpu_display_init();
	if (ret) {
		cdh_ethtool_exit();
		cdh_thermal_sysfs_exit();
		cdh_time_uptime_exit();
		cdh_cpufreq_sysfs_exit();
		cdh_cpu_cache_sysfs_exit();
		cdh_cpu_midr_sysfs_exit();
		cdh_cpu_topology_exit();
		cdh_meminfo_exit();
		cdh_uts_exit();
		return ret;
	}

	cdh_nfc_sysfs_init();
	cdh_battery_sysfs_init();
	cdh_sched_proc_init();

	pr_info("loaded gki_abi_release=%s\n", cdh_gki_abi_release);
	return 0;
}

static void __exit cdh_device_info_exit(void)
{
	cdh_sched_proc_exit();
	cdh_battery_sysfs_exit();
	cdh_nfc_sysfs_exit();
	cdh_cpu_display_exit();
	cdh_ethtool_exit();
	cdh_thermal_sysfs_exit();
	cdh_time_uptime_exit();
	cdh_cpufreq_sysfs_exit();
	cdh_cpu_cache_sysfs_exit();
	cdh_cpu_midr_sysfs_exit();
	cdh_cpu_topology_exit();
	cdh_meminfo_exit();
	cdh_uts_exit();
	pr_info("unloaded\n");
}

module_init(cdh_device_info_init);
module_exit(cdh_device_info_exit);

MODULE_DESCRIPTION(" Android15 device information display alignment module");
MODULE_AUTHOR("feicong <fei_cong@hotmail.com>");
MODULE_LICENSE("GPL");
