#!/bin/bash
# lantest.sh NETTEST [GAME [SCENARIO ..]]: LAN games between made computers with several networks (Linux, without root). Each is a network namespace; nothing
# leaves this computer. NETTEST is the program built from tests/nettest.cpp.
#   both     two networks in common, one of them /22, and first in each computer's list a network where nobody is
#   firewall the same, the player behind a firewall like that of Windows: only what was asked for comes in, and to a broadcast only an
#            answer to the asking port, not one that is broadcast itself
#   routed   no network in common, only a router between them: found by the address in the settings (LanAddresses)
#   unknown  the same without the address: must not be found
#   nat      each behind a router of its own that hides its address, as on the internet; both have the same address there. The host's
#            router passes on UDP 41000, TCP 41500 and UDP 41501
#   nat2     the same with two players behind the one router, who join at the same moment
# With GAME, the game itself then plays the scenarios (lan-finish and lan-client unless given) as nat: a whole race through both routers,
# which must give the lines of the baseline.
if [ -z "$LANTEST_INSIDE" ]; then
    exec env LANTEST_INSIDE=1 unshare -rnm "$0" "$(realpath "$1")" ${2:+"$(realpath "$2")"} "${@:3}"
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
play() { # NAME, EXIT CODE EXPECTED, NAMESPACE OF A SECOND PLAYER
    for c in host client; do mkdir -p $T/$c/RaymanM; done
    RAYMANM_USER_DIR=$T/host ip netns exec host "$NT" lan host > $T/h.txt 2> /dev/null & host=$!; sleep 1
    if [ -n "$3" ]; then
        rm -rf $T/$3; cp -r $T/client $T/$3
        RAYMANM_USER_DIR=$T/$3 ip netns exec $3 "$NT" lan join 3 > $T/c2.txt 2> /dev/null & second=$!
    fi
    RAYMANM_USER_DIR=$T/client ip netns exec client "$NT" lan join ${3:+3} > $T/c.txt 2> /dev/null; r=$?
    if [ -n "$3" ]; then wait $second; r=$((r + $?)); fi
    kill $host 2> /dev/null; wait 2> /dev/null
    [ $r = $2 ] && w=ok || { w=FAILED; bad=1; }
    echo "$1: $w; $(tail -1 $T/c.txt)"
}
NT=$1; bad=0
alone host 198.18.10.1/24; alone client 198.18.90.1/24
link host 198.18.20.1/22 client 198.18.20.2/22
link host 198.18.30.1/24 client 198.18.30.2/24
play both 0
ip netns exec client nft -f - << END
table ip w {
    set asked { type inet_service; flags dynamic,timeout; timeout 3s; }
    chain out { type filter hook output priority 0; fib daddr type broadcast add @asked { udp sport }; }
    chain in { type filter hook input priority 0; policy drop; ct state established,related accept; fib daddr type local udp dport @asked accept; }
}
END
play firewall 0
ip netns exec client nft delete table ip w
ip -n client link set y1 down; ip -n client link set y2 down
link host 198.18.40.1/24 router 198.18.40.2/24; link client 198.18.50.1/24 router 198.18.50.2/24
ip netns exec router sh -c 'echo 1 > /proc/sys/net/ipv4/ip_forward'
ip -n host route add default via 198.18.40.2; ip -n client route add default via 198.18.50.2
play unknown 1
printf '[RaymanM]\nLanAddresses=198.18.40.1\n' > $T/client/Ubi.ini
play routed 0
nat() { # NAMESPACE, DEVICE OUTSIDE: hides who is behind it, and lets nothing in that was not asked for
    ip netns exec $1 nft -f - << END
table ip n {
    chain out { type nat hook postrouting priority 100; oifname "$2" masquerade random; }
    chain in { type nat hook prerouting priority -100; }
    chain pass { type filter hook forward priority 0; policy drop; ct state established,related accept; iifname != "$2" accept; ct status dnat accept; }
}
END
    ip netns exec $1 sh -c 'echo 1 > /proc/sys/net/ipv4/ip_forward'
}
for n in host client; do for i in x3 y3 x4 y4; do ip -n $n link set $i down 2> /dev/null; done; done
for n in player hostrouter clientrouter; do ip netns add $n; ip -n $n link set lo up; done
link host 198.18.60.10/24 hostrouter 198.18.60.1/24; link client 198.18.60.10/24 clientrouter 198.18.60.1/24
link hostrouter 198.18.70.1/24 clientrouter 198.18.70.2/24
link player 198.18.61.10/24 clientrouter 198.18.61.1/24
ip -n host route replace default via 198.18.60.1; ip -n client route replace default via 198.18.60.1; ip -n player route add default via 198.18.61.1
nat hostrouter x7; nat clientrouter y7
for p in "udp dport 41000" "tcp dport 41500" "udp dport 41501"; do
    ip netns exec hostrouter nft add rule ip n in iifname x7 $p counter dnat to 198.18.60.10
done
printf '[RaymanM]\nLanAddresses=198.18.70.1\n' > $T/client/Ubi.ini
play nat 0
play nat2 0 player
if [ -n "$2" ]; then
    G=$2; shift 2; [ $# = 0 ] && set -- lan-finish lan-client
    for s in "$@"; do
        far() { ip netns exec $1 python3 -I "$(dirname "$0")/farlan.py" "$G" $2 $s --same --against tests/baseline/ref "${@:3}"; }
        far host 0 > $T/h.txt 2>&1 & host=$!; sleep 1
        far client 1 --peer 198.18.70.1 > $T/c.txt 2>&1; r=$?
        wait $host && [ $r = 0 ] && w=ok || { w=FAILED; bad=1; }
        echo "nat $s: $w"; grep -hE "^$s-. |Error" $T/h.txt $T/c.txt
    done
fi
[ -n "$LANTEST_RULES" ] && ip netns exec hostrouter nft list chain ip n in
exit $bad
