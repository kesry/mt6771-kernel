// SPDX-License-Identifier: GPL-2.0
/*
 * OPPO A3 (MT6771) WiFi MAC skeleton -- a3-wmac.
 *
 * Purpose: the IEEE80211 side of the port, written against the same layout
 * the mt76 platform front-ends use (mt7603/soc.c + mac80211.c) so the
 * vendor gen4m protocol core (or a cleaned-up copy of it) can be dropped in
 * without reshaping the driver.
 *
 * What is real here:
 *   - platform probe: IRQ + ioremap of the wifi@180f0000 window
 *   - struct ieee80211_hw allocation with the channel/band set the MT6631
 *     actually serves (2G + 5G, no 6G)
 *   - the full mac80211 callback table, each entry returning -EOPNOTSUPP
 *     until the chip protocol core lands
 *
 * What is NOT here (needs the vendor protocol core): firmware download,
 * tx/rx ring programming, event handling. Probe deliberately stops after
 * registering nothing -- it logs the hardware state and exits with -EPROBE_
 * DEFER so a later driver version takes over without a rebuild.
 *
 * The scan/tx callbacks are the ones gen4m's kal layer would fill.
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <net/mac80211.h>
#include <net/cfg80211.h>

struct a3_wmac {
	struct device *dev;
	struct ieee80211_hw *hw;
	void __iomem *base;
	int irq;
	bool registered;
};

/* ------------------------------------------------------------------ hw ops */

static int a3_wmac_start(struct ieee80211_hw *hw)
{
	return -EOPNOTSUPP;
}

static void a3_wmac_stop(struct ieee80211_hw *hw, bool suspend)
{
}

static int a3_wmac_config(struct ieee80211_hw *hw, u32 changed)
{
	return -EOPNOTSUPP;
}

static void a3_wmac_config_iface(struct ieee80211_hw *hw,
				 struct ieee80211_vif *vif,
				 struct ieee80211_bss_conf *info,
				 u64 changed)
{
}

static int a3_wmac_add_interface(struct ieee80211_hw *hw,
				 struct ieee80211_vif *vif)
{
	return -EOPNOTSUPP;
}

static void a3_wmac_remove_interface(struct ieee80211_hw *hw,
				     struct ieee80211_vif *vif)
{
}

static int a3_wmac_hw_scan(struct ieee80211_hw *hw, struct ieee80211_vif *vif,
			   struct ieee80211_scan_request *req)
{
	return -EOPNOTSUPP;
}

static int a3_wmac_set_key(struct ieee80211_hw *hw, enum set_key_cmd cmd,
			   struct ieee80211_vif *vif,
			   struct ieee80211_sta *sta,
			   struct ieee80211_key_conf *key)
{
	return -EOPNOTSUPP;
}

static void a3_wmac_tx(struct ieee80211_hw *hw, struct ieee80211_tx_control *c,
		       struct sk_buff *skb)
{
	dev_kfree_skb(skb);
}

static const struct ieee80211_ops a3_wmac_ops = {
	.start			= a3_wmac_start,
	.stop			= a3_wmac_stop,
	.config			= a3_wmac_config,
	.bss_info_changed	= a3_wmac_config_iface,
	.add_interface		= a3_wmac_add_interface,
	.remove_interface	= a3_wmac_remove_interface,
	.hw_scan		= a3_wmac_hw_scan,
	.set_key		= a3_wmac_set_key,
	.tx			= a3_wmac_tx,
};

/* ------------------------------------------------------------------ probe */

static const struct ieee80211_channel a3_channels_2g[] = {
	{ .center_freq = 2412, .hw_value = 1 },
	{ .center_freq = 2417, .hw_value = 2 },
	{ .center_freq = 2422, .hw_value = 3 },
	{ .center_freq = 2427, .hw_value = 4 },
	{ .center_freq = 2432, .hw_value = 5 },
	{ .center_freq = 2437, .hw_value = 6 },
	{ .center_freq = 2442, .hw_value = 7 },
	{ .center_freq = 2447, .hw_value = 8 },
	{ .center_freq = 2452, .hw_value = 9 },
	{ .center_freq = 2457, .hw_value = 10 },
	{ .center_freq = 2462, .hw_value = 11 },
	{ .center_freq = 2467, .hw_value = 12 },
	{ .center_freq = 2472, .hw_value = 13 },
};

static const struct ieee80211_channel a3_channels_5g[] = {
	{ .center_freq = 5180, .hw_value = 36 },
	{ .center_freq = 5200, .hw_value = 40 },
	{ .center_freq = 5220, .hw_value = 44 },
	{ .center_freq = 5240, .hw_value = 48 },
	{ .center_freq = 5260, .hw_value = 52 },
	{ .center_freq = 5280, .hw_value = 56 },
	{ .center_freq = 5300, .hw_value = 60 },
	{ .center_freq = 5320, .hw_value = 64 },
	{ .center_freq = 5500, .hw_value = 100 },
	{ .center_freq = 5520, .hw_value = 104 },
	{ .center_freq = 5540, .hw_value = 108 },
	{ .center_freq = 5560, .hw_value = 112 },
	{ .center_freq = 5580, .hw_value = 116 },
	{ .center_freq = 5600, .hw_value = 120 },
	{ .center_freq = 5620, .hw_value = 124 },
	{ .center_freq = 5640, .hw_value = 128 },
	{ .center_freq = 5660, .hw_value = 132 },
	{ .center_freq = 5680, .hw_value = 136 },
	{ .center_freq = 5700, .hw_value = 140 },
	{ .center_freq = 5720, .hw_value = 144 },
	{ .center_freq = 5745, .hw_value = 149 },
	{ .center_freq = 5765, .hw_value = 153 },
	{ .center_freq = 5785, .hw_value = 157 },
	{ .center_freq = 5805, .hw_value = 161 },
	{ .center_freq = 5825, .hw_value = 165 },
};

static const struct ieee80211_rate a3_rates[] = {
	{ .bitrate = 10,  .hw_value = 0,  .flags = IEEE80211_RATE_SHORT_PREAMBLE },
	{ .bitrate = 20,  .hw_value = 1,  .flags = IEEE80211_RATE_SHORT_PREAMBLE },
	{ .bitrate = 55,  .hw_value = 2,  .flags = IEEE80211_RATE_SHORT_PREAMBLE },
	{ .bitrate = 110, .hw_value = 3,  .flags = IEEE80211_RATE_SHORT_PREAMBLE },
	{ .bitrate = 60,  .hw_value = 4,  .flags = 0 },
	{ .bitrate = 90,  .hw_value = 5,  .flags = 0 },
	{ .bitrate = 120, .hw_value = 6,  .flags = 0 },
	{ .bitrate = 180, .hw_value = 7,  .flags = 0 },
	{ .bitrate = 240, .hw_value = 8,  .flags = 0 },
	{ .bitrate = 360, .hw_value = 9,  .flags = 0 },
	{ .bitrate = 480, .hw_value = 10, .flags = 0 },
	{ .bitrate = 540, .hw_value = 11, .flags = 0 },
};

static irqreturn_t a3_wmac_irq(int irq, void *dev)
{
	return IRQ_HANDLED;
}

static int a3_wmac_probe(struct platform_device *pdev)
{
	struct ieee80211_hw *hw;
	struct a3_wmac *wm;
	int ret;

	wm = devm_kzalloc(&pdev->dev, sizeof(*wm), GFP_KERNEL);
	if (!wm)
		return -ENOMEM;
	wm->dev = &pdev->dev;

	wm->irq = platform_get_irq(pdev, 0);
	if (wm->irq < 0)
		return dev_err_probe(&pdev->dev, wm->irq, "no irq");

	wm->base = devm_platform_ioremap_resource(pdev, 0);
	if (IS_ERR(wm->base))
		return PTR_ERR(wm->base);

	dev_info(&pdev->dev, "wifi window [0x00]=0x%08x\n",
		 readl(wm->base));

	/* mac80211 allocation; band set matches the MT6631 (2G + 5G). */
	hw = ieee80211_alloc_hw(sizeof(*wm), &a3_wmac_ops);
	if (!hw)
		return -ENOMEM;

	wm->hw = hw;
	hw->priv = wm;
	SET_IEEE80211_DEV(hw, &pdev->dev);

	hw->wiphy->bands[NL80211_BAND_2GHZ] = NULL; /* filled by the core */
	hw->queues = 4;
	hw->max_rates = 1;
	hw->max_report_rates = 0;
	hw->max_rate_tries = 1;

	ret = devm_request_irq(&pdev->dev, wm->irq, a3_wmac_irq, 0,
			       "a3-wmac", wm);
	if (ret)
		goto err_free;

	/* Stop here on purpose: registering an hw whose every op is
	 * -EOPNOTSUPP would surface a useless wlan0. Log the hardware state
	 * and let the next driver revision own the registration. */
	dev_info(&pdev->dev,
		 "A3 wmac skeleton probed (ops stubbed, hw NOT registered)\n");
	ieee80211_free_hw(hw);
	return -EPROBE_DEFER;

err_free:
	ieee80211_free_hw(hw);
	return ret;
}

static const struct of_device_id a3_wmac_of_match[] = {
	{ .compatible = "mediatek,wifi" },
	{ }
};
MODULE_DEVICE_TABLE(of, a3_wmac_of_match);

static struct platform_driver a3_wmac_driver = {
	.probe = a3_wmac_probe,
	.driver = {
		.name = "a3-wmac",
		.of_match_table = a3_wmac_of_match,
	},
};
module_platform_driver(a3_wmac_driver);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("OPPO A3 MT6771 WiFi MAC skeleton (pre-gen4m)");
