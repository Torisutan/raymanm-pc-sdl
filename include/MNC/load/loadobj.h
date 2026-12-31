/*
 * MNC/load/loadobj.h -- the engine's structures built from the image of an area.
 *
 * The files hold images of memory with 32-bit pointers, low byte first. An image stays as it is in the file; the loaders of the modules
 * (their Specif folders) read it field by field and fill the engine's own structures. A loader is one function that fills one structure
 * and one MNC_tdstLoader that names it; memory, lists and pointers to what is loaded already are done here.
 */
#ifndef MNC_LOAD_LOADOBJ_H
#define MNC_LOAD_LOADOBJ_H

/* a place in the image of an area; 0: none */
typedef unsigned int MNC_tdxAddress;

typedef void MNC_tdfnLoad(void *_p_vObject, MNC_tdxAddress _xAddress);

typedef struct MNC_tdstLoader_
{
    char *szName;
    MNC_tdfnLoad *p_fn_vLoad;
    unsigned int ulSizeInFile;
    unsigned int ulSize;
} MNC_tdstLoader;

/* lists without pointers. Floats are copied as bits: also for vectors, matrices and all else that is 4 bytes on every system */
extern const MNC_tdstLoader MNC_g_stLoadBytes;
extern const MNC_tdstLoader MNC_g_stLoadWords;
extern const MNC_tdstLoader MNC_g_stLoadFloats;
/* places that hold a pointer, filled by who asks for them */
extern const MNC_tdstLoader MNC_g_stLoadPointers;

/* the area's .lvl and .ptr (name without extension); returns the address of its first byte, 0: no file. The area before is freed */
MNC_tdxAddress MNC_fn_xOpenImage(char *_szAreaName, int _lAreaId);
/* the image only, when nothing more is loaded from it and no other area leads into it: what was built from it stays */
void MNC_fn_vEndLoad(int _lAreaId);
/* the image and all that was built from it; other areas get back the pointers that this one had changed */
void MNC_fn_vCloseImage(int _lAreaId);

unsigned char MNC_fn_ucRead(MNC_tdxAddress _xAddress);
unsigned short MNC_fn_uwRead(MNC_tdxAddress _xAddress);
unsigned int MNC_fn_ulRead(MNC_tdxAddress _xAddress);
int MNC_fn_lRead(MNC_tdxAddress _xAddress);
float MNC_fn_xRead(MNC_tdxAddress _xAddress);
void MNC_fn_vReadBytes(void *_p_vBytes, MNC_tdxAddress _xAddress, int _lNumber);
void MNC_fn_vReadFloats(void *_p_vFloats, MNC_tdxAddress _xAddress, int _lNumber);
/* where a pointer of the image leads; 0 for a value that is no pointer */
MNC_tdxAddress MNC_fn_xReadPointer(MNC_tdxAddress _xAddress);

/* _pp_vField, a pointer of the structure being filled, gets the _lNumber objects its place in the image leads to. They are filled after
   the structures asked for before */
void MNC_fn_vLoad(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber);
/* _pp_vField gets a list of _lNumber pointers; the caller loads each of them from the address returned, 0: no list */
MNC_tdxAddress MNC_fn_xLoadPointers(void *_pp_vField, MNC_tdxAddress _xAddress, int _lNumber);
/* _pp_vField gets memory that no other structure leads to, all 0, for the caller to fill; NULL where nothing is to be filled now */
void MNC_fn_vLoadOwn(void *_pp_vField, MNC_tdxAddress _xAddress, unsigned int _ulSize);
/* a text with its closing 0 */
void MNC_fn_vLoadString(void *_pp_vField, MNC_tdxAddress _xAddress);
/* a string that may get longer, up to _ulRoom bytes */
void MNC_fn_vLoadText(void *_pp_vField, MNC_tdxAddress _xAddress, unsigned int _ulRoom);
/* what stands inside the structure being filled and has pointers leading to it (the anchor of a list, a matrix), or a variable of the game;
   it is cleared first */
void MNC_fn_vLoadInside(void *_p_vObject, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader, int _lNumber);
/* a field of the structure being filled that pointers lead to; the structure itself is loaded as usual */
void MNC_fn_vLoadPlace(void *_p_vField, MNC_tdxAddress _xAddress);
/* as MNC_fn_vLoad for an object that belongs to a list or another structure: found when everything is loaded. _p_stLoader NULL: a pointer
   to anything */
void MNC_fn_vLoadReference(void *_pp_vField, MNC_tdxAddress _xAddress, const MNC_tdstLoader *_p_stLoader);
/* what was loaded from an area with this loader */
void MNC_fn_vForEachObject(int _lAreaId, const MNC_tdstLoader *_p_stLoader, void (*_p_fn_vDo)(void *_p_vObject));
/* memory that lives as long as the area, all 0 */
void *MNC_fn_p_vAlloc(int _lAreaId, unsigned int _ulSize);
/* fills all that was asked for, then sets the pointers in other areas that the opened ones change (the links behind the table of a .ptr) */
void MNC_fn_vFinishLoad(void);

#endif
