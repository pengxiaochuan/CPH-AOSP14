#! /system/bin/sh

if [[ -f /data/local/tmp/test.sh ]]; then   # test.sh需要替换为回调脚本名称
    timeout -s 9 10 sh /data/local/tmp/test.sh
fi

