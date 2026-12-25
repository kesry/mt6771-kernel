# OPPO A3 / MT6771 主线内核

给 OPPO A3（PADT00，MediaTek MT6771 / Helio P60，ARMv8-A 64 位）用的主线 Linux 内核仓库。
本仓库只放内核源码与适配补丁；移植文档、脚本、CI 与系统镜像在
[mt6771-ci](https://github.com/kesry/mt6771-ci)，UEFI 引导在
[edk2](https://github.com/kesry/edk2)。

> 当前状态（2026-12-25）：仓库刚初始化，只有本说明；内核源码与适配补丁待从旧单仓
> [kesry/edk2-mt6771](https://github.com/kesry/edk2-mt6771)（`kernel/6.18/`、`kernel/6.12.115/`）
> 整理迁入。项目整体规划见工作区根目录的 `README.md`。

## 分支约定

- `main` 只放内核，不放文档、脚本或打包产物（当前只有本 README 占位）。
- 每移植一个上游版本，建一条 `a3-<上游版本>` 分支，例如 `a3-6.18.58`。
- 分支的第一个提交是**纯上游**源码基线（与 kernel.org 原包逐文件一致），OPPO A3 / MT6771
  的适配改动叠加在它之后；每个逻辑改动单独一条 commit，方便换版本时 cherry-pick / rebase。
- 里程碑在分支上打 tag，例如 `a3-6.18.58-bringup1`。
- 适配内容参考旧项目：设备树（MT6771 / OPPO A3）、eMMC、PMIC MT6358、显示 / 触控、
  USB、Wi-Fi / BT（MT6631 / CONSYS / WMT）、VPU 等。

## 凭据

本仓库的 GitHub 凭据保存在本目录的 `security/`（`github_token` 与 `git-credentials`，权限 600）。
`security/` 已写进 `.gitignore`，**禁止提交、禁止写进远程 URL、脚本参数或 commit message**。
`git config --local credential.helper` 指向 `security/git-credentials`，只对本仓库生效。

## 约定

- 构建产物不入库；构建放 CI / 远端构建机。
- 提交信息 `<area>: <summary>`，例如 `dts: 添加 OPPO A3 面板节点`。
- 不把文档、脚本、打包产物提交到本仓库（放 mt6771-ci）。
