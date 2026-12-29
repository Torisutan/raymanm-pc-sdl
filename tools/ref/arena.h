/* Test only: the harness for the original program of Rayman Arena (tools/ref/arena.py). What the harness reads of the
 * engine stands at fixed addresses there; the structures are Rayman M's, as far as the harness reads them the same. */
#undef  g_stEngineStructure
#define g_stEngineStructure         (*(tdstEngineStructure *)0x008B83A0)
#define gp_stDynamicWorld           (*(HIE_tdstSuperObject **)0x008B96D8)
#define ARENA_g_a_ulRandomIndex     ((unsigned long *)0x0083B4E4)
#define GAM_fn_vAskToChangeLevel    (*(void (*)(char *, int))0x0042EEC0)
#define MEC_vInitTranslation        (*(void (*)(void *, void *, void *))0x0054DCC0)
