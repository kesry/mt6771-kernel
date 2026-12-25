// SPDX-License-Identifier: GPL-2.0
/*
 * OPPO A3 (MT6771) wmt platform bridge -- skeleton.
 *
 * The vendor stack splits responsibilities like this:
 *
 *   wlan/gen4m (vendor repo)  --calls-->  wmt_drv (vendor repo)
 *        wmt_drv --calls--> wmt_build_in_adapter  --calls-->  THIS bridge
 *
 * The bridge is the platform's answer to "give me thermal readings, dump the
 * clocks, trigger a chip assert". gen4m registers itself against the stub
 * API (mtk_wcn_cmb_stub.h); this side only has to provide the five callbacks
 * below (three are enough for CONNAC-1 chips like the MT6631 here).
 *
 * clock_fail_dump reuses the register set already proven in
 * a3-consys-power.c / a3-gpu-power.c, so a bus-hang post-mortem shows the
 * whole chain in one dmesg tail.
 *
 * Everything is wired but the exported registration symbol is not consumed
 * until the vendor wmt_drv lands -- harmless as built-in dead weight, and it
 * removes an entire work item from the gen4m port.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/io.h>
#include <linux/platform_device.h>

#include "wmt_build_in_adapter.h"

/* --- register set (same provenance as a3-consys-power.c) --- */
#define A3_SPM_BASE		0x10006000UL
#define CONN_PWR_CON		0x032c
#define SPM_PWR_STATUS		0x0180
#define A3_INFRA_AO_BASE	0x10001000UL
#define INFRA0_CG_STA		0x90
#define INFRA2_CG_STA		0xac
#define INFRA_PROTEN_STA1	0x228

static int a3_bridge_thermal_query(void)
{
	/* PMIC thermal channel is not wired yet (mt6358 auxadc); report a sane
	 * "no data" so the caller's retry logic is exercised, not a fake 25C. */
	return -ENODATA;
}

static void a3_bridge_clock_fail_dump(void)
{
	void __iomem *p;

	pr_info("A3 WMT bridge: clock fail dump\n");

	p = ioremap(A3_SPM_BASE, 0x1000);
	if (p) {
		pr_info("  SPM PWR_STATUS=0x%08x CONN_PWR_CON=0x%08x\n",
			readl(p + SPM_PWR_STATUS), readl(p + CONN_PWR_CON));
		iounmap(p);
	}
	p = ioremap(A3_INFRA_AO_BASE, 0x1000);
	if (p) {
		pr_info("  INFRA0_CG_STA=0x%08x INFRA2_CG_STA=0x%08x PROTECTEN_STA1=0x%08x\n",
			readl(p + INFRA0_CG_STA), readl(p + INFRA2_CG_STA),
			readl(p + INFRA_PROTEN_STA1));
		iounmap(p);
	}
}

static int a3_bridge_trigger_assert(void)
{
	pr_warn("A3 WMT bridge: assert trigger requested (not wired)\n");
	return -EOPNOTSUPP;
}

/* The vendor adapter (connectivity_build_in_adapter.c) defines these two in
 * its own object; on mainline nothing else provides them yet, so this file
 * owns the registry. When gen4m lands, its wmt_drv calls the setter and the
 * platform side is already wired. */
static struct wmt_platform_bridge bridge;
void wmt_export_platform_bridge_register(struct wmt_platform_bridge *cb)
{
	bridge = *cb;
	pr_info("A3 WMT bridge: platform bridge registered by %ps\n",
		__builtin_return_address(0));
}
EXPORT_SYMBOL_GPL(wmt_export_platform_bridge_register);

void wmt_export_platform_bridge_unregister(void)
{
	memset(&bridge, 0, sizeof(bridge));
}
EXPORT_SYMBOL_GPL(wmt_export_platform_bridge_unregister);

static int __init a3_wmt_bridge_init(void)
{
	/* Pre-fill with the platform implementations so a bus-hang dump is
	 * available even before the vendor stack fills the registry. */
	bridge.thermal_query_cb = a3_bridge_thermal_query;
	bridge.trigger_assert_cb = a3_bridge_trigger_assert;
	bridge.clock_fail_dump_cb = a3_bridge_clock_fail_dump;
	pr_info("A3 WMT bridge skeleton ready (platform defaults)\n");
	return 0;
}
subsys_initcall(a3_wmt_bridge_init);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("OPPO A3 MT6771 wmt platform bridge skeleton");
