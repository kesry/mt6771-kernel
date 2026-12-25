/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __SOC_MEDIATEK_MT6771_PM_DOMAINS_H
#define __SOC_MEDIATEK_MT6771_PM_DOMAINS_H

#include "mtk-pm-domains.h"
#include <dt-bindings/power/mt6771-power.h>

/*
 * MT6771 (OPPO A3 / PADT00) MTCMOS domains.
 *
 * Values taken from the vendor kernel's MTCMOS driver
 * (kernel-4.4/drivers/clk/mediatek/clk-mt6771-pg.c):
 *
 *   DIS_PWR_CON    SPM_REG(0x030C)   DIS_PWR_STA_MASK   BIT(3)
 *   VDE_PWR_CON    SPM_REG(0x0300)   VDE_PWR_STA_MASK   BIT(31)
 *   DIS/VDE_SRAM_PDN      BIT(8)
 *   DIS/VDE_SRAM_PDN_ACK  BIT(12)
 *   PWR_STATUS            SPM_REG(0x0180)
 *   PWR_STATUS_2ND        SPM_REG(0x0184)
 *
 * Only the domains needed to bring the video decoder up are described here.
 * The vendor code additionally clamps the SMI bus around a VDE power
 * transition (SMI_COMMON_SMI_CLAMP_SET, mask BIT(7)); mainline represents that
 * as bp_cfg, which needs the SMI/INFRA register definitions this tree does not
 * carry yet, so it is left out and has to be revisited if the decoder trips on
 * bus transactions during power transitions.
 */

static const struct scpsys_domain_data scpsys_domain_data_mt6771[] = {
	[MT6771_POWER_DOMAIN_DIS] = {
		.name = "dis",
		.sta_mask = BIT(3),
		.ctl_offs = 0x030c,
		.pwr_sta_offs = 0x0180,
		.pwr_sta2nd_offs = 0x0184,
		.sram_pdn_bits = GENMASK(8, 8),
		.sram_pdn_ack_bits = GENMASK(12, 12),
		.caps = MTK_SCPD_DOMAIN_SUPPLY,
	},
	[MT6771_POWER_DOMAIN_VDEC] = {
		.name = "vdec",
		.sta_mask = BIT(31),
		.ctl_offs = 0x0300,
		.pwr_sta_offs = 0x0180,
		.pwr_sta2nd_offs = 0x0184,
		.sram_pdn_bits = GENMASK(8, 8),
		.sram_pdn_ack_bits = GENMASK(12, 12),
	},
};

static const struct scpsys_soc_data mt6771_scpsys_data = {
	.domains_data = scpsys_domain_data_mt6771,
	.num_domains = ARRAY_SIZE(scpsys_domain_data_mt6771),
};

#endif /* __SOC_MEDIATEK_MT6771_PM_DOMAINS_H */
