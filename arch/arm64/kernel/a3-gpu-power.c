// SPDX-License-Identifier: GPL-2.0
/*
 * TEMPORARY bring-up aid for the OPPO A3 (MT6771) GPU / panfrost.
 *
 * History of this hack (see docs/worklog.md for the full evidence chain):
 *   v154..v157 used the MT8173 scpsys offsets (SPM_MFG_PWR_CON 0x214,
 *   SPM_PWR_STATUS 0x60c). On MT6771 those are simply different registers:
 *   the 0x2c0/0x2c4 writes read back 0 and panfrost kept failing with
 *   "gpu soft/hard reset timed out" (-110) on every boot.
 *
 * The REAL MT6771 register map comes from the vendor tree,
 *   drivers/clk/mediatek/clk-mt6771-pg.c  ("MTCMOS" section):
 *
 *   SPM base 0x10006000:
 *     PWR_STATUS        0x0180   PWR_STATUS_2ND     0x0184
 *     MFG_PWR_CON       0x0338   sta BIT(4)  SRAM_PDN BIT(8) ACK BIT(12)
 *     MFG_ASYNC_PWR_CON 0x0334   sta BIT(23)
 *     MFG_2D_PWR_CON    0x0348   sta BIT(22) SRAM_PDN BIT(8) ACK BIT(12)
 *     MFG_CORE0_PWR_CON 0x034c   sta BIT(7)  SRAM_PDN BIT(8) ACK BIT(12)
 *     MFG_CORE1_PWR_CON 0x0310   sta BIT(20) SRAM_PDN BIT(8) ACK BIT(12)
 *     PWR_RST_B BIT(0) PWR_ISO BIT(1) PWR_ON BIT(2) PWR_ON_2ND BIT(3)
 *     PWR_CLK_DIS BIT(4)
 *
 *   Power-on order in the vendor gpufreq code is
 *     MFG_ASYNC -> MFG -> MFG_CORE0 -> MFG_CORE1 -> MFG_2D
 *   (mtk_gpufreq_core.c mt_gpufreq_enable_MTCMOS()), and none of the MFG
 *   domains need bus-protect work on the power-ON direction.
 *
 * The MFG clock path was already verified alive on #35:
 *   mfg_sel -> mfgpll_ck, MFGPLL enabled, BG3D gate clear.
 * So the missing piece really was powering the MFG sub-domains at the right
 * addresses.
 *
 * Delete once a proper MT6771 pm-domain driver exists.
 */

#include <linux/init.h>
#include <linux/io.h>
#include <linux/delay.h>
#include <linux/kernel.h>

#define A3_SPM_BASE		0x10006000UL
#define A3_SPM_SIZE		0x1000

#define SPM_PWR_STATUS		0x0180
#define SPM_PWR_STATUS_2ND	0x0184

#define MFG_ASYNC_PWR_CON	0x0334
#define MFG_PWR_CON		0x0338
#define MFG_CORE1_PWR_CON	0x0310
#define MFG_2D_PWR_CON		0x0348
#define MFG_CORE0_PWR_CON	0x034c

#define PWR_RST_B		BIT(0)
#define PWR_ISO			BIT(1)
#define PWR_ON			BIT(2)
#define PWR_ON_2ND		BIT(3)
#define PWR_CLK_DIS		BIT(4)
#define SRAM_PDN		BIT(8)
#define SRAM_PDN_ACK		BIT(12)

#define MFG_STA_MASK		BIT(4)
#define MFG_CORE0_STA_MASK	BIT(7)
#define MFG_CORE1_STA_MASK	BIT(20)
#define MFG_2D_STA_MASK		BIT(22)
#define MFG_ASYNC_STA_MASK	BIT(23)

struct a3_gpu_domain {
	const char *name;
	u32 ctl_offs;
	u32 sta_mask;
	bool sram;
};

static const struct a3_gpu_domain a3_gpu_domains[] = {
	{ "mfg_async", MFG_ASYNC_PWR_CON, MFG_ASYNC_STA_MASK, false },
	{ "mfg",       MFG_PWR_CON,       MFG_STA_MASK,       true  },
	{ "mfg_core0", MFG_CORE0_PWR_CON, MFG_CORE0_STA_MASK, true  },
	{ "mfg_core1", MFG_CORE1_PWR_CON, MFG_CORE1_STA_MASK, true  },
	{ "mfg_2d",    MFG_2D_PWR_CON,    MFG_2D_STA_MASK,    true  },
};

static int __init a3_gpu_domain_on(void __iomem *spm,
				  const struct a3_gpu_domain *d)
{
	void __iomem *ctl = spm + d->ctl_offs;
	u32 val, i;
	int on = 0;

	val = readl(ctl);
	pr_info("A3 GPU: %-9s ctl=0x%08x\n", d->name, val);

	if (!(val & PWR_ON)) {
		writel(val | PWR_ON, ctl);
		val = readl(ctl);
		writel(val | PWR_ON_2ND, ctl);
	}

	for (i = 0; i < 2000; i++) {
		u32 s1 = readl(spm + SPM_PWR_STATUS);
		u32 s2 = readl(spm + SPM_PWR_STATUS_2ND);

		if ((s1 & d->sta_mask) && (s2 & d->sta_mask)) {
			on = 1;
			break;
		}
		udelay(10);
	}
	if (!on)
		pr_warn("A3 GPU: %-9s PWR_ACK timeout\n", d->name);

	val = readl(ctl);
	val &= ~PWR_CLK_DIS;
	writel(val, ctl);
	val &= ~PWR_ISO;
	writel(val, ctl);
	val |= PWR_RST_B;
	writel(val, ctl);

	if (d->sram) {
		val = readl(ctl);
		val &= ~SRAM_PDN;
		writel(val, ctl);
		for (i = 0; i < 2000; i++) {
			if (!(readl(ctl) & SRAM_PDN_ACK))
				break;
			udelay(10);
		}
	}

	pr_info("A3 GPU: %-9s done ctl=0x%08x ack=%d\n",
		d->name, readl(ctl), on);
	return 0;
}

static int __init a3_gpu_power_init(void)
{
	void __iomem *spm;
	int i;

	spm = ioremap(A3_SPM_BASE, A3_SPM_SIZE);
	if (!spm) {
		pr_warn("A3 GPU: cannot ioremap SPM\n");
		return 0;
	}

	pr_info("A3 GPU: MT6771 MFG power-on (vendor clk-mt6771-pg.c map)\n");
	for (i = 0; i < ARRAY_SIZE(a3_gpu_domains); i++)
		a3_gpu_domain_on(spm, &a3_gpu_domains[i]);
	iounmap(spm);
	return 0;
}
subsys_initcall(a3_gpu_power_init);
