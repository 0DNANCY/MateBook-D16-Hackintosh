#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
umask 077
label=io.github.0dnancy.bltp7840
domain="gui/$(id -u)"
job="$domain/$label"
agent="$HOME/Library/LaunchAgents/$label.plist"
app="$HOME/Applications/BLTP7840 Recovery.app"
exe="$app/Contents/MacOS/BLTPRecovery"
log="$HOME/Library/Logs/BLTP7840-Recovery.log"
fail(){ echo "$*" >&2; exit 1; }
[[ $EUID != 0 ]] || fail "请用当前桌面用户运行，无需 sudo。"
launchctl print "$domain" >/dev/null || fail "请登录桌面后运行。"
unload(){
 if launchctl print "$job" >/dev/null 2>&1; then
   launchctl bootout "$job" || fail "停止服务失败。"
 fi
}
case "${1:-}" in
stop)
 unload
 rm -f "$agent"
 echo "已停止自动恢复并取消登录自启动。应用和日志已保留。"
 exit 0;;
start) ;;
*) fail "请选择 start 或 stop。";;
esac
[[ -x ./BLTPRecovery ]] || fail "请完整解压工具包，并保留执行权限。"
./BLTPRecovery --test || fail "程序自检失败。"
mkdir -p "$HOME/Applications" "${agent%/*}" "${log%/*}"
tmp=$(mktemp -d "$HOME/Applications/.bltp.XXXXXXXX")
trap 'rm -rf "$tmp"' EXIT
bundle="$tmp/BLTP7840 Recovery.app"
mkdir -p "$bundle/Contents/MacOS"
install -m 755 BLTPRecovery "$bundle/Contents/MacOS/BLTPRecovery"
info="$bundle/Contents/Info.plist"
plutil -create xml1 "$info"
plutil -insert CFBundleIdentifier -string "$label" "$info"
plutil -insert CFBundleExecutable -string BLTPRecovery "$info"
plutil -insert CFBundleName -string "BLTP7840 Recovery" "$info"
plutil -insert CFBundlePackageType -string APPL "$info"
plutil -insert LSUIElement -bool YES "$info"
codesign -s - --force "$bundle"
codesign --verify --strict "$bundle"
p="$tmp/agent.plist"
plutil -create xml1 "$p"
plutil -insert Label -string "$label" "$p"
plutil -insert ProgramArguments -json '[]' "$p"
plutil -insert ProgramArguments.0 -string "$exe" "$p"
plutil -insert RunAtLoad -bool YES "$p"
plutil -insert KeepAlive -bool YES "$p"
plutil -insert ThrottleInterval -integer 30 "$p"
plutil -insert StandardOutPath -string "$log" "$p"
plutil -insert StandardErrorPath -string "$log" "$p"
plutil -lint "$p" >/dev/null
if [[ -e "$app" ]]; then
 [[ ! -L "$app" && "$(plutil -extract CFBundleIdentifier raw "$app/Contents/Info.plist")" == "$label" ]] || fail "安装目录已有其他应用，请先检查。"
fi
unload
if [[ -e "$app" ]]; then mv "$app" "$tmp/previous.app"; fi
mv "$bundle" "$app" || { if [[ -d "$tmp/previous.app" ]]; then mv "$tmp/previous.app" "$app"; fi; exit 1; }
mv "$p" "$agent"
launchctl enable "$job"
launchctl bootstrap "$domain" "$agent"
echo "已注册登录自启动。若系统提示，请在输入监控中允许 $app"
sleep 2
if launchctl print "$job" | grep -q 'state = running'; then
 echo "后台进程正在运行。请滑动触摸板并查看日志确认输入。"
else
 echo "进程尚未持续运行，请检查设备与输入监控权限。服务会重试。"
fi
echo "日志位于 $log"
