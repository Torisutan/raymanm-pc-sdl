#if !defined(__FONPUB_H__)
#define __FONPUB_H__

#undef EXTERN
#undef extern
#if !defined(FON_MainFile)
#define EXTERN extern
#else
#define EXTERN
#endif

#ifdef  __cplusplus
extern "C" {
#endif

typedef long FON_tdxHandleOfText;
#define FON_C_xInvalidTextHandle ((FON_tdxHandleOfText) (-1))
/* the room of each text of the tables, with its closing 0: scripts write into them */
#define FON_C_ulSizeOfText 256

#undef EXTERN
#undef extern

extern void FON_fn_vInitFonts(void);
#ifdef ACTIVE_EDITOR
#endif

#ifdef  __cplusplus
}
#endif

#endif
