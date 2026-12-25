// SPDX-License-Identifier: GPL-2.0
/*
 * a3-touch-timeline - find out *when* the Novatek touch stops answering.
 *
 * Every attempt so far was made after boot, when the DSI panel had already
 * been taken over and reset by mtk_dsi.  If the touch core answers early and
 * goes away once the panel is initialised, a single late probe can never see
 * it.  This driver samples i2c0 in a tight loop from early boot and logs the
 * transition, which turns "it never answers" into a timestamped fact.
 */
#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/workqueue.h>

#define A3_BUS		0
#define A3_POLL_MS	200
#define A3_POLL_CNT	75	/* 75 * 200 ms = 15 s */

struct a3_tl {
	struct delayed_work work;
	int count;
	struct i2c_adapter *adap;
};

static void a3_tl_work(struct work_struct *w)
{
	struct a3_tl *tl = container_of(to_delayed_work(w), struct a3_tl, work);
	u8 addr = 0x62;
	char buf[2] = { 0x00, 0x69 };	/* vendor nvt_bootloader_reset */
	u8 rb[1];
	struct i2c_msg msg[2];
	int ret;

	tl->adap = i2c_get_adapter(A3_BUS);
	if (!tl->adap) {
		pr_info("a3-tl: no adapter for bus %d\n", A3_BUS);
		return;
	}

	/* try the vendor's reset command: this is what Android sends first */
	msg[0].addr = addr;
	msg[0].flags = 0;
	msg[0].len = sizeof(buf);
	msg[0].buf = buf;

	ret = i2c_transfer(tl->adap, msg, 1);

	/* also try a plain read so a write-only quirk shows up */
	msg[0].addr = addr;
	msg[0].flags = 0;
	msg[0].len = 1;
	msg[0].buf = buf;
	msg[1].addr = addr;
	msg[1].flags = I2C_M_RD;
	msg[1].len = 1;
	msg[1].buf = rb;
	{
		int r2 = i2c_transfer(tl->adap, msg, 2);

		if (ret >= 1 || r2 == 2)
			pr_info("a3-tl[%d]: 0x%02x ALIVE (wr=%d rd=%d)\n",
				tl->count, addr, ret, r2);
		else if (tl->count % 10 == 0)
			pr_info("a3-tl[%d]: 0x%02x silent (wr=%d rd=%d)\n",
				tl->count, addr, ret, r2);
	}

	i2c_put_adapter(tl->adap);
	tl->adap = NULL;

	if (++tl->count < A3_POLL_CNT)
		schedule_delayed_work(&tl->work, msecs_to_jiffies(A3_POLL_MS));
	else
		pr_info("a3-tl: done\n");
}

static struct a3_tl *a3_tl_ctx;

static int __init a3_tl_init(void)
{
	a3_tl_ctx = kzalloc(sizeof(*a3_tl_ctx), GFP_KERNEL);
	if (!a3_tl_ctx)
		return -ENOMEM;

	INIT_DELAYED_WORK(&a3_tl_ctx->work, a3_tl_work);
	schedule_delayed_work(&a3_tl_ctx->work, msecs_to_jiffies(300));
	pr_info("a3-tl: sampling i2c%d for 0x62\n", A3_BUS);
	return 0;
}

static void __exit a3_tl_exit(void)
{
	if (a3_tl_ctx) {
		cancel_delayed_work_sync(&a3_tl_ctx->work);
		kfree(a3_tl_ctx);
	}
}

module_init(a3_tl_init);
module_exit(a3_tl_exit);

MODULE_DESCRIPTION("OPPO A3 touch presence timeline probe");
MODULE_LICENSE("GPL");
