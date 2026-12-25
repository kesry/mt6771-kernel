# OPPO A3 / MT6771 主线内核

给 OPPO A3（PADT00，MediaTek MT6771 / Helio P60，ARMv8-A 64 位）用的主线 Linux 内核仓库。
**本仓库只提供内核树，不提供补丁文件**；适配改动直接合入内核树提交。移植文档、脚本、CI 与系统镜像在
[mt6771-ci](https://github.com/kesry/mt6771-ci)，UEFI 引导在
[edk2](https://github.com/kesry/edk2)。

> 当前状态（2026-12-25）：`padt00-v6.18.58` 分支已创建并推送，包含完整 Linux 6.18.58 内核树：
> 纯上游 6.18.58 基线 + 旧项目 `kernel/6.18/` 的板级补丁 + connectivity / ccci / vpu 随附代码 +
> `a3_defconfig`。`main` 只放本说明与仓库约定。项目整体规划见工作区根目录的 `README.md`。

## 分支约定

- 内核树分支命名 `padt00-v<上游版本>`，例如 `padt00-v6.18.58`。
- 分支是**完整内核树**：上游源码 + 适配改动直接以提交形式合入，**不存放补丁文件**（仓库里没有 `patches/`）。
- 分支的第一个提交是**纯上游**源码基线（与 kernel.org 原包逐文件一致），OPPO A3 / MT6771 的适配改动
  叠加在它之后；每个逻辑改动单独一条 commit，方便后续换版本时对比和整理。
- `main` 只放仓库说明与约定，不放内核源码；内核源码在各 `padt00-v<版本>` 分支。
- 里程碑可在分支上打 tag，例如 `padt00-v6.18.58-bringup1`。
- 已迁入版本：`padt00-v6.18.58`（Linux 6.18.58）。旧项目的 `kernel/6.12.115/` 尚未迁入。
- 适配内容参考旧项目：设备树（MT6771 / OPPO A3）、eMMC、PMIC MT6358、显示 / 触控、
  USB、Wi-Fi / BT（MT6631 / CONSYS / WMT）、VPU 等。

## `padt00-v6.18.58` 的来源

| 项 | 来源 |
| --- | --- |
| 上游基线 | kernel.org `linux-6.18.58.tar.xz`，sha256 `069b19f9032c4dac8149ae4b6520c35debca0f42a9f6d52ee55ba6ca9b818013` |
| 板级补丁 | 旧项目 `edk2-mt6771/kernel/6.18/patches/` 的 0001–0008，已按顺序合入内核树（仓库内不保留补丁文件） |
| connectivity | 旧项目 `kernel/6.18/connectivity/` → `drivers/misc/mediatek-connectivity/` |
| modem | 旧项目 `kernel/6.18/ccci/`、`ccci_util/`、`ccci_probe/` → `drivers/misc/mediatek-ccci*` |
| 硬件编解码 | 旧项目 `kernel/6.18/vpu/` → `drivers/misc/mediatek-a3codec/` |
| 配置 | 旧项目 `kernel/6.18/config.fragment` + 构建脚本选项合并进 `arch/arm64/configs/a3_defconfig` |

旧项目的 `kernel/6.18/pinctrl/`（out-of-tree 模块）、`fnnas/kmod/`、`tools/a3-peek/` 等不属于内核树，未迁入本仓库。

## 约定

- 构建产物不入库；构建放 CI / 远端构建机。
- 提交信息 `<area>: <summary>`，例如 `dts: 添加 OPPO A3 面板节点`。
- 不把补丁文件、文档、脚本、打包产物提交到本仓库（文档/脚本/CI 放 mt6771-ci）。
