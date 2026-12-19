# 华为 MateBook D 16 · macOS Tahoe 26

适用于 **MCLG-XX / Core i5-13500H / BIOS 1.20** 的 OpenCore 实验配置，基于 Tahoe26-test13。包含本次启用的组件、触摸板驱动源码与独立恢复工具。未包含 macOS 安装镜像。

> **已知问题**　原机能进入系统，但启动期间仍有长鸣。移动外接鼠标后，内置触摸板可能失效。请备好外接鼠标和可独立启动的备用 EFI。

## 下载 test13 · VoodooHDA 音频测试版

[下载含 VoodooHDA 的 EFI](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/download/test13-hda/MateBook-D16-Tahoe26-test13-HDA-EFI.zip) · [音频版发布说明与校验值](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/tag/test13-hda)

当前 main 分支已启用 VoodooHDA_BL 3.7.1 alpha，用于测试 SN6140 音频，限定 Darwin 25.x。其他 EFI 配置与原版一致。仅测试音频时无需重装触摸板工具。

### 音频验证与回退

1. 按下方「使用前」准备测试 U 盘，先调低音量。进入系统后运行 `kmutil showloaded | grep -i voodoohda` 检查驱动是否加载。
2. 在「系统设置 → 声音」分别检查输出和输入设备。用低音量音频测试内置扬声器，插入耳机检查切换，再用录音测试麦克风。驱动加载成功仅说明内核已加载该组件。
3. 若无声、爆音或启动异常，改用下方原版 EFI，或在测试盘的 `Kernel → Add` 中将 `VoodooHDA_BL.kext` 的 `Enabled` 改为 `false`。请勿同时启用 AppleALC。

### 原版与触摸板工具

[下载不含 VoodooHDA 的原版 EFI](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/download/test13/MateBook-D16-Tahoe26-test13-EFI.zip) · [下载触摸板恢复工具](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/download/test13/BLTP7840-Recovery-test13-v2.zip) · [发布说明与校验值](https://github.com/0DNANCY/MateBook-D16-Hackintosh/releases/tag/test13)

EFI 压缩包解压后只有一个 `EFI` 目录。请先按下方步骤补齐设备信息。触摸板工具在进入 macOS 后使用，不需要放入 EFI 分区。

## 目前可用的功能

以下结果来自原机未启用 VoodooHDA 的 test13 实测记录，音频版尚未实机验证，其他 BIOS、面板和硬件组合可能不同。

| 功能 | 已确认的范围 |
| --- | --- |
| 系统启动 | 原机可进入 macOS Tahoe 26 桌面 |
| 电池 | 系统能识别电池，启用了 SSDT-BATBYTE、ECEnabler 和 SMCBatteryManager。电量精度和续航未验证 |
| 触摸板 | BLTP13 驱动已加载。手动恢复后可单指移动指针、双指滚动，仍可能复发 |
| 外接鼠标 | 实测可移动指针，建议保留用于触摸板失效时操作 |

## 已知问题和未验证项目

| 项目 | 现象与处理 |
| --- | --- |
| 启动长鸣 | 停用 VoodooHDA 后仍出现，原因未确定。触摸板恢复工具无法处理长鸣 |
| 触摸板失效 | 移动外接鼠标后可能失效。实测只收到 ID 1 鼠标报告，内核自动恢复未奏效。可试用下方用户态工具，收到 ID 4 后再测试滑动和滚动 |
| 图形与睡眠 | 本机调试期间出现过 GPU 挂起与内核崩溃，尚未确认与唤醒的因果关系。test13 不包含后续离线实验补丁，睡眠前请保存工作 |
| 音频 | 音频测试版已配置 VoodooHDA_BL，驱动加载、扬声器、耳机和麦克风均待实测。原版未启用该驱动 |
| 键盘 | `ps2kbdonly=1` 已生效，本次启动日志未见 PS/2 输入超时。功能键未完整测试 |
| 其他待测 | AX201 联网、蓝牙、核显硬件加速、亮度调节、摄像头和全部 USB 端口均缺少完整的 test13 实测结论 |

## 使用前

1. 备份现有 EFI，并确认备用启动盘可用。将本仓库的 `EFI` 目录复制到测试 U 盘的 EFI 分区根目录，保留原系统盘。
2. 只编辑 U 盘上的 `EFI/OC/config.plist`。在 `PlatformInfo → Generic` 下为 `MacBookPro16,2` 生成并填写自己的 `SystemSerialNumber`、`MLB`、`SystemUUID` 和 6 字节的 `ROM`。仓库中的前三项已清空，ROM 已置零。不要提交个人配置。
3. 检查安全设置。此版本使用 `SecureBootModel=Disabled`、`csr-active-config=03080000`，并启用 AMFIAnchor 和调试启动参数。请先评估这些设置对系统保护的影响。
4. 使用 OpenCore 1.0.8 的 `ocvalidate` 校验修改后的配置，再从 U 盘启动。若无法启动，请切回备用 EFI。公开版已通过配置校验，脱敏后未重新实机启动。

## 触摸板失效时如何恢复

工具仅适用于 Intel Mac 环境下由 VoodooI2CHID 驱动的 BLTP7840（VID 347d，PID 7840）。原机曾用手动工具恢复指针与双指滚动。若设备完全没有报告，或卡顿时仍上报正常多点数据，工具可能无效。

### 一键启用或停止自动恢复（v2）

下载上方 **BLTP7840-Recovery-test13-v2.zip**，完整解压到本地。无需修改 EFI 或使用 sudo。若之前已安装旧版后台服务，请先用旧版停止脚本关闭它，并退出前台监测工具。

1. **启用**　双击 `启用自动恢复.command`。脚本自动安装 `~/Applications/BLTP7840 Recovery.app` 并立即启动。以后每次开机登录当前用户后自动运行，可关闭终端。登录界面及其他用户账户不生效。
2. **首次授权**　打开“系统设置 → 隐私与安全性 → 输入监控”，允许 **BLTP7840 Recovery**。若列表中没有该应用，点击加号，按 Command+Shift+G 输入 `~/Applications`，选择该应用。授权后如需重启进程，重新双击启用脚本。若系统阻止后台项目，请检查“通用 → 登录项与扩展”。
3. **验证**　在触摸板上滑动，用访达的“前往文件夹”打开 `~/Library/Logs`，查看 `BLTP7840-Recovery.log`。本次启动后出现 `Receiving trackpad reports` 表示收到报告，`Multitouch confirmed` 表示发送恢复请求后收到多点报告。仅显示后台进程运行不能证明已获得输入权限。
4. **停止**　双击 `停止自动恢复.command`，立即停止服务并移除当前用户的登录自启动项。应用、日志和系统授权会保留，之后可再次启用。若要卸载，请先停止，再删除上述应用和日志，并在输入监控中移除授权。

后台服务使用 `~/Library/LaunchAgents/io.github.0dnancy.bltp7840.plist`。进程退出后由系统重试，启动间隔限制为 30 秒。工具仅检查目标设备报告格式，日志不记录触摸坐标。若始终无法接收报告，请停止服务并检查设备和权限。

### 手动恢复一次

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
