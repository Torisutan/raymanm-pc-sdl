/* netcrypt.c -- encryption between a game and the server for games over the internet */
#include <string.h>

#include "NET/netcrypt.h"
#include "monocypher/monocypher.h"

/* ---- Noise ---- */

static void fn_vHMAC(unsigned char *p_ucOut, const unsigned char *p_ucKey, const unsigned char *p_ucIn, size_t ulSize)
{
    crypto_blake2b_ctx stHash;
    unsigned char      a128_uc[128];
    int                i;

    memset(a128_uc, 0x36, 128);
    for (i = 0; i < 64; i++)
        a128_uc[i] ^= p_ucKey[i];
    crypto_blake2b_init(&stHash, 64);
    crypto_blake2b_update(&stHash, a128_uc, 128);
    crypto_blake2b_update(&stHash, p_ucIn, ulSize);
    crypto_blake2b_final(&stHash, p_ucOut);
    for (i = 0; i < 128; i++)
        a128_uc[i] ^= 0x36 ^ 0x5C;
    crypto_blake2b_init(&stHash, 64);
    crypto_blake2b_update(&stHash, a128_uc, 128);
    crypto_blake2b_update(&stHash, p_ucOut, 64);
    crypto_blake2b_final(&stHash, p_ucOut);
    crypto_wipe(a128_uc, 128);
}

static void fn_vMakeTwo(const unsigned char *p_ucChain, const unsigned char *p_ucIn, size_t ulSize, unsigned char *p_ucFirst, unsigned char *p_ucSecond)
{
    unsigned char a64_ucKey[64], a65_uc[65];

    fn_vHMAC(a64_ucKey, p_ucChain, p_ucIn, ulSize);
    a65_uc[0] = 1;
    fn_vHMAC(p_ucFirst, a64_ucKey, a65_uc, 1);
    memcpy(a65_uc, p_ucFirst, 64);
    a65_uc[64] = 2;
    fn_vHMAC(p_ucSecond, a64_ucKey, a65_uc, 65);
    crypto_wipe(a64_ucKey, 64);
    crypto_wipe(a65_uc, 65);
}

static void fn_vMixHash(NET_tdstHandshake *p_st, const void *p_v, size_t ulSize)
{
    crypto_blake2b_ctx stHash;

    crypto_blake2b_init(&stHash, 64);
    crypto_blake2b_update(&stHash, p_st->a64_ucHash, 64);
    crypto_blake2b_update(&stHash, p_v, ulSize);
    crypto_blake2b_final(&stHash, p_st->a64_ucHash);
}

static void fn_vMixKey(NET_tdstHandshake *p_st, const unsigned char *p_ucSecret, const unsigned char *p_ucPublic)
{
    unsigned char a32_ucShared[32], a64_ucChain[64], a64_ucKey[64];

    crypto_x25519(a32_ucShared, p_ucSecret, p_ucPublic);
    fn_vMakeTwo(p_st->a64_ucChain, a32_ucShared, 32, a64_ucChain, a64_ucKey);
    memcpy(p_st->a64_ucChain, a64_ucChain, 64);
    memcpy(p_st->a32_ucKey, a64_ucKey, 32);
    crypto_wipe(a32_ucShared, 32);
    crypto_wipe(a64_ucKey, 64);
}

static void fn_vSealWith(const unsigned char *p_ucKey, unsigned long long ullNumber, const unsigned char *p_ucWith, size_t ulWith,
                         const unsigned char *p_ucIn, size_t ulSize, unsigned char *p_ucOut)
{
    crypto_aead_ctx stContext;
    unsigned char   a12_ucNonce[12] = { 0 };
    int             i;

    for (i = 0; i < 8; i++)
        a12_ucNonce[4 + i] = (unsigned char)(ullNumber >> (8 * i));
    crypto_aead_init_ietf(&stContext, p_ucKey, a12_ucNonce);
    crypto_aead_write(&stContext, p_ucOut, p_ucOut + ulSize, p_ucWith, ulWith, p_ucIn, ulSize);
    crypto_wipe(&stContext, sizeof(stContext));
}

static int fn_bOpenWith(const unsigned char *p_ucKey, unsigned long long ullNumber, const unsigned char *p_ucWith, size_t ulWith,
                        const unsigned char *p_ucIn, size_t ulSize, unsigned char *p_ucOut)
{
    crypto_aead_ctx stContext;
    unsigned char   a12_ucNonce[12] = { 0 };
    int             i, lResult;

    for (i = 0; i < 8; i++)
        a12_ucNonce[4 + i] = (unsigned char)(ullNumber >> (8 * i));
    crypto_aead_init_ietf(&stContext, p_ucKey, a12_ucNonce);
    lResult = crypto_aead_read(&stContext, p_ucOut, p_ucIn + ulSize, p_ucWith, ulWith, p_ucIn, ulSize);
    crypto_wipe(&stContext, sizeof(stContext));
    return lResult == 0;
}

static void fn_vStart(NET_tdstHandshake *p_st)
{
    static const char s_szName[] = "Noise_NX_25519_ChaChaPoly_BLAKE2b";

    memset(p_st, 0, sizeof(*p_st));
    memcpy(p_st->a64_ucHash, s_szName, sizeof(s_szName) - 1);
    memcpy(p_st->a64_ucChain, p_st->a64_ucHash, 64);
    fn_vMixHash(p_st, NET_C_szOnlineMagic, NET_C_lMagicSize);
}

static void fn_vSplit(NET_tdstHandshake *p_st, NET_tdstKey *p_stFromPlayer, NET_tdstKey *p_stFromServer)
{
    unsigned char a64_ucFirst[64], a64_ucSecond[64];

    fn_vMakeTwo(p_st->a64_ucChain, NULL, 0, a64_ucFirst, a64_ucSecond);
    memcpy(p_stFromPlayer->a32_ucKey, a64_ucFirst, 32);
    memcpy(p_stFromServer->a32_ucKey, a64_ucSecond, 32);
    p_stFromPlayer->ullNumber = p_stFromServer->ullNumber = 0;
    crypto_wipe(a64_ucFirst, 64);
    crypto_wipe(a64_ucSecond, 64);
    crypto_wipe(p_st, sizeof(*p_st));
}

void NET_fn_vGetPublicKey(unsigned char *p_ucPublic, const unsigned char *p_ucSecret)
{
    crypto_x25519_public_key(p_ucPublic, p_ucSecret);
}

void NET_fn_vHandshakeAsk(NET_tdstHandshake *p_st, const unsigned char *p_ucRandom, unsigned char *p_ucAsk)
{
    fn_vStart(p_st);
    memcpy(p_st->a32_ucSecret, p_ucRandom, 32);
    crypto_x25519_public_key(p_ucAsk, p_ucRandom);
    fn_vMixHash(p_st, p_ucAsk, 32);
    fn_vMixHash(p_st, NULL, 0);
}

/* 32 bytes of the key of this connection, 32 + 16 of the lasting one, 16 of an empty message */
void NET_fn_vHandshakeAnswer(const unsigned char *p_ucSecret, const unsigned char *p_ucRandom, const unsigned char *p_ucAsk, unsigned char *p_ucAnswer,
                             NET_tdstKey *p_stSend, NET_tdstKey *p_stReceive)
{
    NET_tdstHandshake st;
    unsigned char     a32_ucPublic[32];

    fn_vStart(&st);
    fn_vMixHash(&st, p_ucAsk, 32);
    fn_vMixHash(&st, NULL, 0);
    crypto_x25519_public_key(p_ucAnswer, p_ucRandom);
    fn_vMixHash(&st, p_ucAnswer, 32);
    fn_vMixKey(&st, p_ucRandom, p_ucAsk);
    crypto_x25519_public_key(a32_ucPublic, p_ucSecret);
    fn_vSealWith(st.a32_ucKey, 0, st.a64_ucHash, 64, a32_ucPublic, 32, p_ucAnswer + 32);
    fn_vMixHash(&st, p_ucAnswer + 32, 48);
    fn_vMixKey(&st, p_ucSecret, p_ucAsk);
    fn_vSealWith(st.a32_ucKey, 0, st.a64_ucHash, 64, NULL, 0, p_ucAnswer + 80);
    fn_vSplit(&st, p_stReceive, p_stSend);
}

int NET_fn_bHandshakeEnd(NET_tdstHandshake *p_st, const unsigned char *p_ucAnswer, unsigned char *p_ucServer, NET_tdstKey *p_stSend, NET_tdstKey *p_stReceive)
{
    fn_vMixHash(p_st, p_ucAnswer, 32);
    fn_vMixKey(p_st, p_st->a32_ucSecret, p_ucAnswer);
    if (!fn_bOpenWith(p_st->a32_ucKey, 0, p_st->a64_ucHash, 64, p_ucAnswer + 32, 32, p_ucServer))
        return 0;
    fn_vMixHash(p_st, p_ucAnswer + 32, 48);
    fn_vMixKey(p_st, p_st->a32_ucSecret, p_ucServer);
    if (!fn_bOpenWith(p_st->a32_ucKey, 0, p_st->a64_ucHash, 64, p_ucAnswer + 80, 0, NULL))
        return 0;
    fn_vSplit(p_st, p_stSend, p_stReceive);
    return 1;
}

/* ---- messages and packets ---- */

void NET_fn_vSeal(const unsigned char *p_ucKey, unsigned long long ullNumber, const void *p_vIn, int lSize, unsigned char *p_ucOut)
{
    fn_vSealWith(p_ucKey, ullNumber, NULL, 0, p_vIn, (size_t)lSize, p_ucOut);
}

int NET_fn_bOpen(const unsigned char *p_ucKey, unsigned long long ullNumber, const unsigned char *p_ucIn, int lSize, unsigned char *p_ucOut)
{
    return lSize >= NET_C_lSealSize && fn_bOpenWith(p_ucKey, ullNumber, NULL, 0, p_ucIn, (size_t)(lSize - NET_C_lSealSize), p_ucOut);
}

int NET_fn_lSealPacket(NET_tdstKey *p_stKey, const unsigned char *p_ucId, const void *p_vIn, int lSize, unsigned char *p_ucOut)
{
    int i;

    memcpy(p_ucOut, p_ucId, NET_C_lPacketIdSize);
    for (i = 0; i < 8; i++)
        p_ucOut[NET_C_lPacketIdSize + i] = (unsigned char)(p_stKey->ullNumber >> (8 * i));
    fn_vSealWith(p_stKey->a32_ucKey, p_stKey->ullNumber++, p_ucOut, NET_C_lPacketHead, p_vIn, (size_t)lSize, p_ucOut + NET_C_lPacketHead);
    return lSize + NET_C_lPacketMore;
}

int NET_fn_lOpenPacket(const unsigned char *p_ucKey, NET_tdstWindow *p_stWindow, const unsigned char *p_ucIn, int lSize, unsigned char *p_ucOut, int *p_bNewest)
{
    unsigned long long ullNumber = 0, ullBack;
    int                i;

    if (lSize < NET_C_lPacketMore)
        return -1;
    for (i = 0; i < 8; i++)
        ullNumber |= (unsigned long long)p_ucIn[NET_C_lPacketIdSize + i] << (8 * i);
    *p_bNewest = ullNumber >= p_stWindow->ullNext;
    ullBack = p_stWindow->ullNext - 1 - ullNumber;
    if (ullNumber == ~0ull || (!*p_bNewest && (ullBack > 63 || (p_stWindow->ullSeen >> ullBack & 1))))
        return -1;
    lSize -= NET_C_lPacketMore;
    if (!fn_bOpenWith(p_ucKey, ullNumber, p_ucIn, NET_C_lPacketHead, p_ucIn + NET_C_lPacketHead, (size_t)lSize, p_ucOut))
        return -1;
    if (*p_bNewest)
    {
        ullBack = ullNumber + 1 - p_stWindow->ullNext;
        p_stWindow->ullSeen = ullBack > 63 ? 0 : p_stWindow->ullSeen << ullBack;
        p_stWindow->ullSeen |= 1;
        p_stWindow->ullNext = ullNumber + 1;
    }
    else
        p_stWindow->ullSeen |= 1ull << ullBack;
    return lSize;
}
