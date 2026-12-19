# 华为 MateBook D 16 · macOS Tahoe 26

适用于 **MCLG-XX / Core i5-13500H / BIOS 1.20** 的 OpenCore 实验配置，基于 Tahoe26-test13。仅收录本次启用的组件和触摸板驱动源码。未包含 macOS 安装镜像。

> **已知问题**　原机能进入系统，但启动期间仍有长鸣。移动外接鼠标后，内置触摸板可能失效。请备好外接鼠标和可独立启动的备用 EFI。

## 下载 test13

[下载 EFI ZIP](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/download/test13/MateBook-D16-Tahoe26-test13-EFI.zip) · [下载触摸板恢复工具](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/download/test13/BLTP7840-Recovery-test13.zip) · [发布说明与校验值](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/tag/test13)

EFI 压缩包解压后只有一个 `EFI` 目录。请先按下方步骤补齐设备信息。触摸板工具在进入 macOS 后使用，不需要放入 EFI 分区。

## 实机记录

| 项目 | test13 结果 |
| --- | --- |
| 电池 | 系统可见电池，启用 SSDT-BATBYTE、ECEnabler 和 SMCBatteryManager |
| BLTP7840 v7 | BLTP13 驱动已加载。失效时持续收到 ID 1 报告，内核自动恢复未奏效。手动干预后 ID 4、指针与滚动恢复 |
| 键盘 | 启用了 `ps2kbdonly=1`，本次日志未见 PS/2 超时，长鸣原因待查 |
| 音频 | 未加载 VoodooHDA |
| Intel AX201 与核显 | 配置包含 AirportItlwm 和 WhateverXe，联网与硬件加速效果待验证 |

## 使用前

1. 备份现有 EFI，并确认备用启动盘可用。将本仓库的 `EFI` 目录复制到测试 U 盘的 EFI 分区根目录，保留原系统盘。
2. 只编辑 U 盘上的 `EFI/OC/config.plist`。在 `PlatformInfo → Generic` 下为 `MacBookPro16,2` 生成并填写自己的 `SystemSerialNumber`、`MLB`、`SystemUUID` 和 6 字节的 `ROM`。仓库中的前三项已清空，ROM 已置零。不要提交个人配置。
3. 检查安全设置。此版本使用 `SecureBootModel=Disabled`、`csr-active-config=03080000`，并启用 AMFIAnchor 和调试启动参数。请先评估这些设置对系统保护的影响。
4. 使用 OpenCore 1.0.8 的 `ocvalidate` 校验修改后的配置，再从 U 盘启动。若无法启动，请切回备用 EFI。公开版已通过配置校验，脱敏后未重新实机启动。

## 触摸板失效时如何恢复

工具仅适用于 Intel Mac 环境下由 VoodooI2CHID 驱动的 BLTP7840（VID 347d，PID 7840）。原机曾用手动工具恢复指针与双指滚动。若设备完全没有报告，或卡顿时仍上报正常多点数据，工具可能无效。

1. 下载上方触摸板恢复工具，解压后打开 `BLTP7840` 文件夹。请保留脚本和可执行文件在同一目录。若已有自动恢复服务，请先停用，避免同时运行多个工具。
2. 双击 **恢复触摸板.command**，在内置触摸板上连续画圈，等待约 12 秒。若脚本发送了恢复请求，请继续滑动，最多再等约 12 秒。
3. 看到“已确认恢复多点触控报告”后，试一下单指移动和双指滚动。若显示“已在多点触控模式”，工具没有发送切换请求。若未确认恢复，脚本会停止，每次运行最多发送一次请求。
4. 若无法访问设备，请检查“系统设置 → 隐私与安全性 → 输入监控”中终端的权限，按提示重启终端再试。若未找到设备，请核对驱动与硬件 ID。

**可选的临时自动恢复**　在终端输入 `cd `，拖入解压后的 BLTP7840 文件夹并回车，再运行 `./BLTPRecovery`。保持终端打开，出现 `Multitouch confirmed` 表示请求后收到了多点报告。按 Control+C 停止，不会安装登录项。不要和手动脚本同时运行。

**从源码构建**　若 macOS 拦截下载的可执行文件，可使用已安装的 Xcode 命令行工具在该目录自行编译，完成后运行手动脚本：

```sh
clang -O2 -framework IOKit -framework CoreFoundation recover.c -o recover
clang -O2 -framework IOKit -framework CoreFoundation BLTPRecovery.c -o BLTPRecovery
bash 恢复触摸板.command
```

## 触摸板开发

[Source/Satellites/VoodooI2CHID/VoodooI2CHID](Source/Satellites/VoodooI2CHID/VoodooI2CHID) 基于 [VoodooI2C 2.9.1](https://github.com/VoodooI2C/VoodooI2C)，包含 BLTP 报告处理和模式恢复逻辑。轮询路径连续检测到 3 个间隔不超过 250 ms 的鼠标报告后尝试恢复，两次写入至少间隔 2 秒。连续两次未恢复就暂停写入，直到再次收到 ID 4。

在 macOS 上运行状态机测试：

```sh
cd Source
clang++ -std=c++14 -ISatellites/VoodooI2CHID/VoodooI2CHID test.cpp -o test
./test
```

重建驱动二进制时，将 [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK/tree/a2ba595133100d5d3bba02c54819b46b792ed6aa) 解压到 Source 下，保留带完整提交哈希的目录名，然后在 Source 中运行 `bash compile.sh && bash link.sh`。输出文件为 VoodooI2CHID，脚本不执行签名或部署。状态机测试无法验证真实 I²C 总线上的报告长度和写入结果。

## 上游项目

感谢 [OpenCorePkg](https://github.com/acidanthera/OpenCorePkg)、[Lilu](https://github.com/acidanthera/Lilu)、[VirtualSMC](https://github.com/acidanthera/VirtualSMC)、[VoodooPS2](https://github.com/acidanthera/VoodooPS2)、[itlwm](https://github.com/OpenIntelWireless/itlwm) 及其他驱动作者。各组件沿用各自的许可证，触摸板源码许可见 [Source/LICENSE.txt](Source/LICENSE.txt)。
