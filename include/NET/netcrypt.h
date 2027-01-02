/* netcrypt.h -- encryption between a game and the server for games over the internet (docs/NETWORK.md, "The relay"); also in tools/server.
   Noise_NX_25519_ChaChaPoly_BLAKE2b (noiseprotocol.org): new keys for each connection, and the player gets the lasting key of the server
   with proof that it has the secret part. Both sides know only after that whom they talk to: the player compares that key. */
#ifndef NETCRYPT_H
#define NETCRYPT_H

#ifdef __cplusplus
extern "C" {
#endif

#define NET_C_szOnlineMagic     "RMON\2"        /* the version of everything between game and server is its last letter */
#define NET_C_lMagicSize        5
#define NET_C_lKeySize          32
#define NET_C_lAskSize          32
#define NET_C_lAnswerSize       96
#define NET_C_lSealSize         16              /* what a sealed message is longer */

/* of one direction; a number is never used twice with a key */
typedef struct
{
    unsigned char      a32_ucKey[NET_C_lKeySize];
    unsigned long long ullNumber;
} NET_tdstKey;

typedef struct
{
    unsigned char a64_ucChain[64], a64_ucHash[64], a32_ucKey[NET_C_lKeySize], a32_ucSecret[NET_C_lKeySize];
} NET_tdstHandshake;

/* the numbers received of packets, which may come twice and in another order */
typedef struct
{
    unsigned long long ullNext, ullSeen;
} NET_tdstWindow;

void NET_fn_vGetPublicKey(unsigned char *p_ucPublic, const unsigned char *p_ucSecret);
/* player: p_ucRandom are 32 new random bytes, p_ucAsk goes to the server */
void NET_fn_vHandshakeAsk(NET_tdstHandshake *p_st, const unsigned char *p_ucRandom, unsigned char *p_ucAsk);
/* server */
void NET_fn_vHandshakeAnswer(const unsigned char *p_ucSecret, const unsigned char *p_ucRandom, const unsigned char *p_ucAsk, unsigned char *p_ucAnswer,
                             NET_tdstKey *p_stSend, NET_tdstKey *p_stReceive);
/* player: false if the answer is not right */
int  NET_fn_bHandshakeEnd(NET_tdstHandshake *p_st, const unsigned char *p_ucAnswer, unsigned char *p_ucServer, NET_tdstKey *p_stSend, NET_tdstKey *p_stReceive);

/* in and out may be the same; out is longer by NET_C_lSealSize */
void NET_fn_vSeal(const unsigned char *p_ucKey, unsigned long long ullNumber, const void *p_vIn, int lSize, unsigned char *p_ucOut);
/* lSize with the seal; false if it was changed */
int  NET_fn_bOpen(const unsigned char *p_ucKey, unsigned long long ullNumber, const unsigned char *p_ucIn, int lSize, unsigned char *p_ucOut);

/* a packet by UDP: 8 bytes of the link, 8 of its number, sealed data */
#define NET_C_lPacketIdSize     8
#define NET_C_lPacketHead       16
#define NET_C_lPacketMore       (NET_C_lPacketHead + NET_C_lSealSize)
int  NET_fn_lSealPacket(NET_tdstKey *p_stKey, const unsigned char *p_ucId, const void *p_vIn, int lSize, unsigned char *p_ucOut);
/* size of the data, -1 if it is not right or came before; p_bNewest: no later one came before it */
int  NET_fn_lOpenPacket(const unsigned char *p_ucKey, NET_tdstWindow *p_stWindow, const unsigned char *p_ucIn, int lSize, unsigned char *p_ucOut, int *p_bNewest);

#ifdef __cplusplus
}
#endif
#endif
