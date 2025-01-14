#!/system/bin/sh
# Copyright Huawei Technologies Co., Ltd. 2020-2020. All rights reserved.

sed -n '1,71p' /proc/cpuinfo > /system/cpuinfo_origin
cat /system/cpuinfo_origin |sed 's/^Features[[:blank:]]*:[[:blank:]].*$/Features        : half thumb fastmult vfp edsp neon vfpv3 tls vfpv4 idiva idivt lpae evtstrm aes pmull sha1 sha2 crc32/g' > /system/cpuinfo_merge
rm -f /system/cpuinfo_origin
chmod 644 /system/cpuinfo_merge
umount /proc/cpuinfo
mount --bind /system/cpuinfo_merge /proc/cpuinfo
mount |grep cpuinfo
