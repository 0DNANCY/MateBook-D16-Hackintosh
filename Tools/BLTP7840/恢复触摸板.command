#!/bin/bash
cd "$(dirname "$0")" || exit 1
echo "请在触摸板上连续画圈，直到显示结果（约 12 秒，发送请求后最多再等 12 秒）。"
./recover "$@"
result=$?
case $result in
 0) ;;
 5) echo "无法访问触摸板。若通过终端运行，请检查终端的输入监控权限。";;
 7) echo "已停止，不会重复切换。";;
 8) echo "设备拒绝切换，已停止。";;
 *) echo "没有找到匹配的 BLTP7840，未修改。";;
esac
exit "$result"
