/* Regression harness: same input, same engine state per frame, in any build. Active only when RM_REGRESS_OUT is set. */
#ifndef APP_REGRESS_H
#define APP_REGRESS_H

#define REGRESS_C_ulFps 60
#define REGRESS_C_iMaxPads 4

typedef struct REGRESS_tdstInput_
{
    unsigned char a_ucKey[256];     /* DirectInput scan codes, 0x80 = down */
    int           lMouseX, lMouseY; /* cursor, client pixels of the 640x480 window */
    int           bClick;           /* left button */
    unsigned int  a_ulPadButtons[REGRESS_C_iMaxPads]; /* a bit for each SDL_GamepadButton */
} REGRESS_tdstInput;

#ifdef __cplusplus
extern "C" {
#endif

int           REGRESS_fn_bActive(void);
int           REGRESS_fn_bNetMenu(void); /* the scenario uses the LAN menu */
/* once per engine frame, before the input is read: writes the line of the frame before, ends the run after the last one */
void          REGRESS_fn_vFrame(void);
unsigned int  REGRESS_fn_ulFrame(void);
void          REGRESS_fn_vGetInput(REGRESS_tdstInput *p_stInput);
/* milliseconds, REGRESS_C_ulFps frames a second. bPoll: called by the engine thread, whose waiting loops must end:
   after many reads in one frame each further one lasts a millisecond; 2: not while a LAN game runs */
unsigned int  REGRESS_fn_ulClock(int bPoll);
int           REGRESS_fn_bEngine(void); /* this is the engine thread, or it does not run yet */
/* rand() and srand() of the engine thread: the generator of Microsoft's C runtime, seed fixed */
int           REGRESS_fn_iRand(void);
/* in a loop that waits for another instance: a frame's time for the others */
void          REGRESS_fn_vWaitForOthers(void);
/* own address in a LAN game on this computer (RM_REGRESS_NET), network order; 0: none */
unsigned int REGRESS_fn_ulNetAddress(void);
/* a packet from this address (network order) is not for this instance: a broadcast reaches the groups running side by side too */
int           REGRESS_fn_bOtherGroup(unsigned int ulAddress);
/* a line that is worse than the computer's own (RM_REGRESS_LINE): the packets that have come are put there and got when their time has come */
int           REGRESS_fn_bLine(void);
int           REGRESS_fn_bLineCut(void);
void          REGRESS_fn_vPutPacket(unsigned int ulSocket, const char *p_cData, int iSize, const void *p_vAddress, int iAddressSize);
int           REGRESS_fn_iGetPacket(unsigned int ulSocket, char *p_cData, int iSize, void *p_vAddress); /* -1: none */
void REGRESS_fn_vResetSockets(void); /* the platform's side: all connections end with a reset */
/* the picture of this frame is asked for (RM_REGRESS_SHOTS) */
int           REGRESS_fn_bShot(unsigned int ulPicture);
float         REGRESS_fn_xPart(void);         /* RM_REGRESS_PART: the picture so far between the frame before and this one */

#ifdef __cplusplus
}
#endif

#endif /* APP_REGRESS_H */
