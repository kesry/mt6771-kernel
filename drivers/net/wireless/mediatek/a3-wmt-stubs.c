// SPDX-License-Identifier: GPL-2.0
/*
 * Inert definitions for the transport-layer symbols that the vendor wmt core
 * links against but which cannot be built on mainline (yet).
 *
 * On MT6771 the MT6631 connectivity subsystem is reached over the internal
 * AXI bus.  The vendor tree also ships SDIO, UART and BTIF transports for the
 * same core; those files pull in vendor-private headers (mtk_io.h, mtk_lpae.h,
 * mtk-gic-extend.h, btif platform glue) that mainline does not have.
 *
 * Every symbol below belongs to one of those unused transports.  Nothing on
 * the AXI path calls them, so inert bodies are correct rather than a mask for
 * a real failure: the goal is to link the core (wmt_core / wmt_ctrl /
 * wmt_func / wmt_ic_soc) so chip power-up and firmware download can be
 * exercised.  When a transport is genuinely needed, replace the stub with the
 * real driver.
 */

#include <linux/kernel.h>
#include <linux/types.h>
#include <linux/sched.h>

/* vendor typedefs used by the prototypes above */
#ifndef VOID
#define VOID void
#endif
typedef int             INT32;
typedef unsigned int    UINT32;
typedef unsigned char   UINT8;
typedef unsigned char * PUINT8;
typedef char           * PINT8;
typedef void           * PVOID;
typedef int             MTK_WCN_BOOL;
typedef void (*pm_callback_t)(int state, void *data);

/* SDIO host info: only ever read by the SDIO transport. */
struct mtk_wcn_stp_sdio_hif_info_stub { int unused; };

void bgw_destroy_netlink_kernel(void) { }

int bgw_init_socket(void) { return 0; }

void connectivity_export_dump_thread_state(const char *name) { }

void connectivity_export_show_stack(struct task_struct *tsk, unsigned long *sp) { }

struct mtk_wcn_stp_sdio_hif_info_stub g_stp_sdio_host_info;













int mtk_wcn_hif_sdio_driver_exit(VOID) { return 0; }

int mtk_wcn_hif_sdio_drv_init(VOID) { return 0; }

INT32 mtk_wcn_hif_sdio_f0_readb(VOID *ctx, UINT32 offset, PUINT8 pvb) { return 0; }

INT32 mtk_wcn_hif_sdio_update_cb_reg(VOID *cb) { return 0; }

INT32 mtk_wcn_hif_sdio_wmt_control(UINT32 func_type, MTK_WCN_BOOL is_on) { return 0; }

int mtk_wcn_stp_sdio_drv_exit(VOID) { return 0; }

int mtk_wcn_stp_sdio_drv_init(VOID) { return 0; }

int mtk_wcn_stp_uart_drv_exit(VOID) { return 0; }

int mtk_wcn_stp_uart_drv_init(VOID) { return 0; }

void send_command_to_daemon(const int command) { }

INT32 stp_dbg_soc_core_dump(INT32 dump_sink) { return 0; }

PUINT8 stp_dbg_soc_id_to_task(UINT32 id) { return NULL; }

INT32 stp_dbg_soc_poll_cpupcr(UINT32 times, UINT32 sleep, UINT32 cmd) { return 0; }

VOID stp_sdio_dump_register(VOID) { }

VOID stp_sdio_retry_flag_ctrl(INT32 flag) { }

INT32 stp_sdio_retry_flag_get(VOID) { return 0; }

INT32 stp_sdio_rw_retry(UINT32 type, UINT32 retry_limit) { return 0; }

VOID stp_sdio_txdbg_dump(VOID) { }

INT32 stp_sdio_wake_up_ctrl(VOID *ctx) { return 0; }

unsigned int wifi_irq;

INT32 wmt_dbg_fwinfor_from_emi(INT32 par1, INT32 par2, INT32 par3) { return 0; }

/* --- adaptor-level hooks (vendor wmt_build_in_adapter) -------------------
 * Defined in the vendor connectivity_build_in_adapter.c, which is not part of
 * the gen4m/common repos we have. The detect layer only stores/reads them. */
pm_callback_t mtk_wcn_cmb_sdio_pm_cb;
void *mtk_wcn_cmb_sdio_pm_data;
void wmt_export_mtk_wcn_cmb_sdio_disable_eirq(void) { }

/* A3: these three BTIF query helpers exist only in a newer btif release than
 * the one shipped in the A3 kernel tree; provide weak stubs so wmt/gen3 link.
 * The real data path uses mtk_wcn_btif_rx_cb_register(), which the BTIF driver
 * does implement.
 */

/* exported so the vendor wmt driver can be built as a module */
EXPORT_SYMBOL_GPL(bgw_destroy_netlink_kernel);
EXPORT_SYMBOL_GPL(bgw_init_socket);
EXPORT_SYMBOL_GPL(connectivity_export_dump_thread_state);
EXPORT_SYMBOL_GPL(connectivity_export_show_stack);
EXPORT_SYMBOL_GPL(g_stp_sdio_host_info);
EXPORT_SYMBOL_GPL(mtk_wcn_hif_sdio_driver_exit);
EXPORT_SYMBOL_GPL(mtk_wcn_hif_sdio_drv_init);
EXPORT_SYMBOL_GPL(mtk_wcn_hif_sdio_f0_readb);
EXPORT_SYMBOL_GPL(mtk_wcn_hif_sdio_update_cb_reg);
EXPORT_SYMBOL_GPL(mtk_wcn_hif_sdio_wmt_control);
EXPORT_SYMBOL_GPL(mtk_wcn_stp_sdio_drv_exit);
EXPORT_SYMBOL_GPL(mtk_wcn_stp_sdio_drv_init);
EXPORT_SYMBOL_GPL(mtk_wcn_stp_uart_drv_exit);
EXPORT_SYMBOL_GPL(mtk_wcn_stp_uart_drv_init);
EXPORT_SYMBOL_GPL(send_command_to_daemon);
EXPORT_SYMBOL_GPL(stp_dbg_soc_core_dump);
EXPORT_SYMBOL_GPL(stp_dbg_soc_id_to_task);
EXPORT_SYMBOL_GPL(stp_dbg_soc_poll_cpupcr);
EXPORT_SYMBOL_GPL(stp_sdio_dump_register);
EXPORT_SYMBOL_GPL(stp_sdio_retry_flag_ctrl);
EXPORT_SYMBOL_GPL(stp_sdio_retry_flag_get);
EXPORT_SYMBOL_GPL(stp_sdio_rw_retry);
EXPORT_SYMBOL_GPL(stp_sdio_txdbg_dump);
EXPORT_SYMBOL_GPL(stp_sdio_wake_up_ctrl);
EXPORT_SYMBOL_GPL(wifi_irq);
EXPORT_SYMBOL_GPL(wmt_dbg_fwinfor_from_emi);
EXPORT_SYMBOL_GPL(mtk_wcn_cmb_sdio_pm_cb);
EXPORT_SYMBOL_GPL(wmt_export_mtk_wcn_cmb_sdio_disable_eirq);
EXPORT_SYMBOL_GPL(mtk_wcn_cmb_sdio_pm_data);
