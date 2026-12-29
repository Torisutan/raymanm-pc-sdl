#ifndef ORB_ORB_HPP
#define ORB_ORB_HPP


#include "NET/netbits.hpp"
#include <list>
#include <math.h>

extern "C"
{
#include "GAM.h"
}

template <class T> class CUnknownList : public std::list<T, CUnknownAllocator<T> >
{
public:
    CUnknownList(void) {}
};

class CORBButton : public CUnknownNetMemory
{
public:
    CORBButton(long lId, long lButtonSet);
    virtual ~CORBButton();
    void fn_vSetStatusFlag(unsigned char ucFlag);
    void fn_vResetStatusFlag(unsigned char ucFlag);
    bool fn_bGetStatusFlag(unsigned char ucFlag);
    long             m_lId;
    long             m_lButtonSet;
    unsigned char    m_bCenter;
    float            m_xWeight;
    float            m_xAngle;
    float            m_xStartAngle;
    float            m_xIconSize;
    float            m_xIconPosition;
    long             m_lFirstPart;
    long             m_lNbParts;
    float            m_xPartAngle;
    char            *m_szName;
    char            *m_szDescription;
    long             m_lUnknown38;
    unsigned char    m_ucStatus;
    long             m_lType;
    long             m_lData;
    void            *m_hIcon;
    void            *m_hInactiveIcon;
    MTH3D_tdstVector m_stIconBasePoint;
};

class CORBButtonSet : public CUnknownNetMemory
{
public:
    CORBButtonSet(long lId, long lDisc);
    virtual ~CORBButtonSet();
    CORBButton *fn_poAddButton(long lId);
    bool              fn_bRemoveButton(long lId);
    CORBButton *fn_poGetFirstButton(void);
    CORBButton *fn_poGetNextButton(void);
    CORBButton *fn_poGetPreviousButton(void);
    CORBButton *fn_poGetCurrentButton(void);
    CORBButton *fn_poGetLastButton(void);
    long                                     m_lId;
    long                                     m_lDisc;
    float                                    m_xAngle;
    float                                    m_xStartAngle;
    long                                     m_lUnknown14;
    HIE_tdxHandleToSuperObject               m_hSeparator;
    CUnknownList<CORBButton *>           m_oButtons;
    CUnknownList<CORBButton *>::iterator m_oIt;
};

class CORBDisc : public CUnknownNetMemory
{
public:
    CORBDisc(long lId, long lOrbit);
    virtual ~CORBDisc();
    CORBButtonSet *fn_poAddButtonSet(long lId);
    bool              fn_bRemoveButtonSet(long lId);
    CORBButtonSet *fn_poGetFirstButtonSet(void);
    CORBButtonSet *fn_poGetNextButtonSet(void);
    CORBButtonSet *fn_poGetPreviousButtonSet(void);
    CORBButtonSet *fn_poGetCurrentButtonSet(void);
    CORBButtonSet *fn_poGetLastButtonSet(void);
    void              fn_vUpdate(void);
    long                                     m_lId;
    long                                     m_lOrbit;
    long                                     m_lUnknownC;
    float                                    m_xStartAngle;
    HIE_tdxHandleToSuperObject               m_hSkin;
    char                                    *m_szName;
    CORBButton                        *m_poCenter;
    CUnknownList<CORBButtonSet *>           m_oButtonSets;
    CUnknownList<CORBButtonSet *>::iterator m_oIt;
    MTH2D_tdstVector                         m_a53_stPoint[53];
    MTH2D_tdstVector                         m_a53_stTexture[53];
    MTH2D_tdstVector                         m_a108_stIcon[108];
};

class CORBOrbit : public CUnknownNetMemory
{
public:
    CORBOrbit(long lId, long lPage);
    virtual ~CORBOrbit();
    CORBDisc *fn_poAddDisc(long lId);
    bool              fn_bRemoveDisc(long lId);
    CORBDisc *fn_poGetFirstDisc(void);
    CORBDisc *fn_poGetNextDisc(void);
    CORBDisc *fn_poGetPreviousDisc(void);
    CORBDisc *fn_poGetCurrentDisc(void);
    CORBDisc *fn_poGetLastDisc(void);
    void              fn_vUpdate(void);
    long                                     m_lId;
    long                                     m_lPage;
    long                                     m_lData;
    float                                    m_xData;
    CUnknownList<CORBDisc *>           m_oDiscs;
    CUnknownList<CORBDisc *>::iterator m_oIt;
};

class CORBPage : public CUnknownNetMemory
{
public:
    CORBPage(long lId, long lBackPage);
    virtual ~CORBPage();
    CORBOrbit *fn_poAddOrbit(long lId);
    bool              fn_bRemoveOrbit(long lId);
    void              fn_vUpdate(void);
    long              m_lId;
    long              m_lBackPage;
    char             *m_szName;
    long              m_lUnknown10;
    void             *m_hCamera;
    void             *m_hTarget;
    void             *m_hCenter;
    void             *m_hSide;
    CORBOrbit *m_poOrbit;
};

class CORBWindow : public CUnknownNetMemory
{
public:
    CORBWindow(long lId);
    virtual ~CORBWindow();
    void fn_vSetStatusFlag(unsigned char ucFlag);
    void fn_vResetStatusFlag(unsigned char ucFlag);
    long             m_lId;
    long             m_lUnknown8;
    char            *m_szName;
    MTH3D_tdstVector m_stTopLeft;
    MTH3D_tdstVector m_stBottomRight;
    unsigned char    m_ucStatus;
};

class CORBMenu
{
public:
    CORBMenu(void);
    virtual ~CORBMenu();
    bool fn_bAddPage(long lId, long lBackPage);
    bool fn_bRemovePage(long lId);
    bool fn_bAddWindow(long lId);
    bool fn_bRemoveWindow(long lId);
    bool fn_bAddOrbit(long lId);
    bool fn_bRemoveOrbit(long lId);
    bool fn_bAddDisc(long lId);
    bool fn_bRemoveDisc(long lId);
    bool fn_bAddButtonSet(long lId);
    bool fn_bRemoveButtonSet(long lId);
    bool fn_bAddButton(long lId);
    bool fn_bRemoveButton(long lId);
    bool fn_bAddCenterButton(long lId);
    bool fn_bRemoveCenterButton(long lId);
    bool fn_bSetCurrentPage(long lId);
    bool fn_bSetCurrentWindow(long lId);
    bool fn_bSetCurrentOrbit(long lId);
    bool fn_bSetCurrentDisc(long lId);
    bool fn_bSetCurrentButtonSet(long lId);
    bool fn_bSetCurrentButton(long lId);
    HIE_tdxHandleToSuperObject fn_hGetRemovedObject(void);
    CORBWindow *fn_poGetFirstWindow(void);
    CORBWindow *fn_poGetNextWindow(void);
    CORBWindow *fn_poGetPreviousWindow(void);
    CORBWindow *fn_poGetLastWindow(void);
    CUnknownMap<long, CORBPage *>      m_oPages;
    CUnknownMap<long, CORBOrbit *>      m_oOrbits;
    CUnknownMap<long, CORBDisc *>      m_oDiscs;
    CUnknownMap<long, CORBButtonSet *>      m_oButtonSets;
    CUnknownMap<long, CORBButton *>      m_oButtons;
    CUnknownMap<long, CORBWindow *>      m_oWindows;
    CORBPage                        *m_poPage;
    CORBOrbit                        *m_poOrbit;
    CORBDisc                        *m_poDisc;
    CORBButtonSet                        *m_poButtonSet;
    CORBButton                        *m_poButton;
    CORBWindow                        *m_poWindow;
    CUnknownList<HIE_tdxHandleToSuperObject> m_oKilled;
    void                                    *m_hPointed;
    void                                    *m_hSelected;
    void                                    *m_hSelectedPointed;
    void                                    *m_hSelectedPlayer2;
    void                                    *m_hSelectedPointedPlayer2;
    void                                    *m_hSelectedPlayer3;
    void                                    *m_hSelectedPointedPlayer3;
    void                                    *m_hSelectedPlayer4;
    void                                    *m_hSelectedPointedPlayer4;
    long                                     m_lModifier4;
    long                                     m_lModifier5;
    unsigned long                            m_ulFrame;
};

class CORBSameId
{
public:
    CORBSameId(long lId) : m_lId(lId) {}
    template <class T> bool operator()(T *po_Element) const { return po_Element->m_lId == m_lId; }
    long m_lId;
};

extern CORBMenu *ORB_g_poMenu;

#endif
