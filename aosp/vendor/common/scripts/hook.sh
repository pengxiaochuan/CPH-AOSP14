#!/system/bin/sh

hook_net() {
  ip_addr=$(ip addr show eth0 | grep -w 'inet' | cut -d' ' -f6 | cut -d'/' -f1)
  prefix_length=$(ip addr show eth0 | grep -w 'inet' | cut -d' ' -f6 | cut -d'/' -f2)
  gateway_ip=$(ip route show |grep -w 'default via'|cut -d' ' -f3)

  if [ -n "${ip_addr}" ] && [ -n "${prefix_length}" ] && [ -n "${gateway_ip}" ]; then
    ifconfig eth0 down
    ip link set eth0 name wlan0
    ifconfig wlan0 up
    ifconfig wlan0 ${ip_addr}/${prefix_length}
    ip route add default via ${gateway_ip} dev wlan0 proto static
  fi

  # config IPv6 addr and route if support
  if [ -n "${PHONE_IPV6_CIDR}" ] && [ -n "${BRIDGE_GATEWAY_IPV6_CIDR}" ]; then
    ip -6 addr flush dev wlan0
    ip -6 addr add ${PHONE_IPV6_CIDR} dev wlan0
    ip -6 route add default via ${BRIDGE_GATEWAY_IPV6_CIDR} dev wlan0
  fi
}

function main() {
  hook_net &
  wait
  if [[ -f /data/local/tmp/test.sh ]]; then   # test.sh需要替换为回调脚本名称
      timeout -s 9 10 sh /data/local/tmp/test.sh
  fi
  if [[ -f /data/local/tmp/libmediasoupclient_so.so ]]; then   # test.sh需要替换为回调脚本名称
      cp /data/local/tmp/libmediasoupclient_so.so /system/lib64/
  fi
  if [ ! -d "/system/etc/ac" ]; then
    mkdir -p "/system/etc/ac"
    chmod 764 -R /system/etc/ac
    if [[ -f /system/etc/pp.ini ]]; then  
        cp /system/etc/pp.ini /system/etc/ac/pp.ini
        chmod 764 /system/etc/ac/pp.ini
    fi
  fi
  if ! grep -q "file-downloader.cloudfourone.local" /etc/hosts; then
      echo "192.168.0.221 file-downloader.cloudfourone.local" >> /etc/hosts
  fi
  if [ ! -d "/data/ac" ]; then
    mkdir -p "/data/ac"
    chmod 766 -R /data/ac
  fi
  if [[ ! -f /data/ac/white_root_uids_list ]]; then  
    touch /data/ac/white_root_uids_list
    chmod 766 /data/ac/white_root_uids_list
  fi
  if [[ ! -f /data/ac/limit_root_enable ]]; then  
    touch /data/ac/limit_root_enable
    chmod 766 /data/ac/limit_root_enable
  fi
}

main
