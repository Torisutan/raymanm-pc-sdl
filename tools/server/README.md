# The server for games over the internet

It keeps a list of games and passes the games' data between players who cannot reach each other. Linux, no library but the C library.

    cc -O2 -I include -o rmserver tools/server/rmserver.c src/NET/netcrypt.c src/NET/monocypher/monocypher.c
    ./rmserver --key rmserver.key

- One port, 41510 unless `--port` says another, **TCP and UDP**, IPv6 and IPv4. The router and the firewall have to let both in.
- A home line often has no IPv4 address of its own. Then only players with IPv6 reach the server, and the DNS name needs an AAAA record with the
  address of the server itself (not of the router), and no A record. The router has to let the port in for that address; nothing is translated.
- `rmserver.key` is the secret key, made at the first start. Keep it: with another one the players are refused until they remove the old
  key from their `Ubi.ini`. The line `ready` shows the public key.
- Players write the name into `Ubi.ini`: `OnlineServer=games.example.org`. To be safe at the first contact too, give them the public key:
  `OnlineServer=games.example.org:41510 KEY`.
- `rmserver.service` runs it under systemd with few rights.
- What it holds back: 32 connections of one address (a /64 of IPv6), 1024 in all, 50 new ones a second, 200 games, 400 links, 64 kB a second
  of each player. Against a flood from one address add a limit in the firewall, for instance 30 new connections a minute.
- It writes only counts, never names or addresses. It could read the games' data, as it opens and seals them again.

Test: `python3 -I tools/servertest.py ./rmserver` (needs `python3-cryptography`), and with the game's network code
`RMSERVER=./rmserver tools/lantest.sh NETTEST`. How it speaks: `docs/NETWORK.md`, "The relay".
