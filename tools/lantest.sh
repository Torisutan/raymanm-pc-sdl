#!/bin/bash
# lantest.sh NETTEST: LAN games between made computers with several networks (Linux, without root). Each is a network namespace; nothing
# leaves this computer. NETTEST is the program built from tests/nettest.cpp.
#   both     two networks in common, one of them /22, and first in each computer's list a network where nobody is
#   routed   no network in common, only a router between them: found by the address in the settings (LanAddresses)
#   unknown  the same without the address: must not be found
if [ -z "$LANTEST_INSIDE" ]; then
    exec env LANTEST_INSIDE=1 unshare -rnm "$0" "$(realpath "$1")"
fi
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
mount -t tmpfs none /run && mkdir -p /run/netns
for n in host client router; do ip netns add $n; ip -n $n link set lo up; done
link() { # NAMESPACE ADDRESS NAMESPACE ADDRESS
    L=$((L + 1)); ip link add x$L type veth peer name y$L
    ip link set x$L netns $1; ip link set y$L netns $3
    ip -n $1 address add $2 broadcast + dev x$L; ip -n $3 address add $4 broadcast + dev y$L
    ip -n $1 link set x$L up; ip -n $3 link set y$L up
}
alone() { ip -n $1 link add nobody type dummy; ip -n $1 address add $2 broadcast + dev nobody; ip -n $1 link set nobody up; }
play() { # NAME, EXIT CODE EXPECTED
    for c in host client; do mkdir -p $T/$c/RaymanM; done
    RAYMANM_USER_DIR=$T/host ip netns exec host "$NT" lan host > $T/h.txt 2> /dev/null & sleep 1
    RAYMANM_USER_DIR=$T/client ip netns exec client "$NT" lan join > $T/c.txt 2> /dev/null; r=$?
    kill $! 2> /dev/null; wait 2> /dev/null
    [ $r = $2 ] && w=ok || { w=FAILED; bad=1; }
    echo "$1: $w; $(tail -1 $T/c.txt)"
}
NT=$1; bad=0
alone host 198.18.10.1/24; alone client 198.18.90.1/24
link host 198.18.20.1/22 client 198.18.20.2/22
link host 198.18.30.1/24 client 198.18.30.2/24
play both 0
ip -n client link set y1 down; ip -n client link set y2 down
link host 198.18.40.1/24 router 198.18.40.2/24; link client 198.18.50.1/24 router 198.18.50.2/24
ip netns exec router sh -c 'echo 1 > /proc/sys/net/ipv4/ip_forward'
ip -n host route add default via 198.18.40.2; ip -n client route add default via 198.18.50.2
play unknown 1
printf '[RaymanM]\nLanAddresses=198.18.40.1\n' > $T/client/Ubi.ini
play routed 0
exit $bad
