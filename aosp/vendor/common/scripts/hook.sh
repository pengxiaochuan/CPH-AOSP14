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
}

function main() {
  hook_net &
  wait
}

main