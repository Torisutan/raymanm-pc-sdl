#include "cpa_std.h"
#include "GAM/Chat.h"
#include "IPT/IPT_Main.h"
#include "NET/netsession.h"
#include <string.h>

#define CHAT_C_NbLines 5
#define CHAT_C_xLineDuration 15000.0f

typedef struct tdstChatLine_
{
    char szText[0x20 + 1];
    char szName[0x10];
    float xTime;
} tdstChatLine;

tdstChatLine CHAT_g_a_stLine[CHAT_C_NbLines];
char CHAT_g_a33_cText[0x20 + 1];
unsigned char CHAT_g_bIsActive = 0;
unsigned char CHAT_g_bIgnoreNextKey = 0;

void CHAT_fn_vClearText(void);
void CHAT_fn_vDeleteLastKey(void);

/* 0x00440210 */
void CHAT_fn_vInit(void)
{
    char i;

    CHAT_fn_vClearText();
    CHAT_g_bIsActive = 0;
    for (i = 0; i < CHAT_C_NbLines; i++)
    {
        strcpy(CHAT_g_a_stLine[i].szText, "");
        strcpy(CHAT_g_a_stLine[i].szName, "");
        CHAT_g_a_stLine[i].xTime = 0.0f;
    }
    CHAT_g_bIgnoreNextKey = 0;
}

/* 0x00440250 */
void CHAT_fn_vActivate(unsigned char _bActive)
{
    if (_bActive != CHAT_g_bIsActive)
    {
        IPT_fn_vEnableInput((unsigned char)(_bActive == 0));
        CHAT_g_bIgnoreNextKey = 1;
        CHAT_g_bIsActive = _bActive;
    }
}

/* 0x00440280 */
unsigned char CHAT_fn_ucIsActive(void)
{
    return CHAT_g_bIsActive;
}

/* 0x00440290 */
char *CHAT_fn_szGetText(void)
{
    return CHAT_g_a33_cText;
}

/* 0x004402A0 */
void CHAT_fn_vClearText(void)
{
    strcpy(CHAT_g_a33_cText, "");
}

/* 0x004402B0 */
unsigned char CHAT_fn_ucAddKey(char _cKey)
{
    unsigned long ulLength;

    if (CHAT_g_bIgnoreNextKey)
    {
        CHAT_g_bIgnoreNextKey = 0;
        return 0;
    }
    if (!CHAT_fn_ucIsActive())
        return 0;
    if (_cKey == 0)
        return 0;
    if (_cKey == '\r')
    {
        NET_fn_vSendChatText(CHAT_fn_szGetText());
        CHAT_fn_vClearText();
        CHAT_fn_vActivate(0);
        return 1;
    }
    if (_cKey == 0x1B)
    {
        CHAT_fn_vClearText();
        CHAT_fn_vActivate(0);
        return 1;
    }
    if (_cKey == '\b')
    {
        CHAT_fn_vDeleteLastKey();
        return 1;
    }
    ulLength = strlen(CHAT_g_a33_cText);
    if (ulLength >= 0x20)
        return 0;
    CHAT_g_a33_cText[ulLength] = _cKey;
    CHAT_g_a33_cText[ulLength + 1] = 0;
    return 1;
}

/* 0x00440370 */
void CHAT_fn_vDeleteLastKey(void)
{
    if (CHAT_fn_ucIsActive() && strlen(CHAT_g_a33_cText) != 0)
        CHAT_g_a33_cText[strlen(CHAT_g_a33_cText) - 1] = 0;
}

/* 0x004403A0 */
void CHAT_fn_vReadKey(void)
{
    unsigned char ucKey;

    if (CHAT_fn_ucIsActive())
    {
        ucKey = IPT_fn_ucGetLastKeyPressedForChat();
        if (ucKey != 0xFF)
            CHAT_fn_ucAddKey(ucKey);
    }
}

/* 0x004403D0 */
void CHAT_fn_vAddLine(char *_szName, char *_szText)
{
    char bFound = 0;
    char cLine = CHAT_C_NbLines - 1;
    char i;

    for (i = 0; i < CHAT_C_NbLines && !bFound; i++)
    {
        if (CHAT_g_a_stLine[i].xTime == 0.0)
        {
            cLine = i;
            bFound = 1;
        }
    }
    if (!bFound)
    {
        memmove(&CHAT_g_a_stLine[0], &CHAT_g_a_stLine[1], sizeof(tdstChatLine) * (CHAT_C_NbLines - 1));
        cLine = CHAT_C_NbLines - 1;
    }
    sprintf(CHAT_g_a_stLine[cLine].szText, "%.32s", _szText);
    sprintf(CHAT_g_a_stLine[cLine].szName, "%.15s", _szName);
    CHAT_g_a_stLine[cLine].xTime = CHAT_C_xLineDuration;
}
