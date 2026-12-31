#ifndef ORB_ORB_HPP
#define ORB_ORB_HPP


#include "NET/netbits.hpp"
#include <list>
#include <math.h>

extern "C"
{
#include "GAM.h"
}

template <class T> class CUnknownList : public std::list<T, CNetAllocator<T> >
{
public:
    CUnknownList(void) {}
};

class CORBButton
{
public:
    NET_M_NewDelete
    CORBButton(int lId, int lButtonSet);
    virtual ~CORBButton();
    void fn_vSetStatusFlag(unsigned char ucFlag);
    void fn_vResetStatusFlag(unsigned char ucFlag);
    bool fn_bGetStatusFlag(unsigned char ucFlag);
    int              m_lId;
    int              m_lButtonSet;
    unsigned char    m_bCenter;
    float            m_xWeight;
    float            m_xAngle;
    float            m_xStartAngle;
    float            m_xIconSize;
    float            m_xIconPosition;
    int              m_lFirstPart;
    int              m_lNbParts;
    float            m_xPartAngle;
    char            *m_szName;
    char            *m_szDescription;
    unsigned char    m_ucStatus;
    int              m_lType;
    int              m_lData;
    void            *m_hIcon;
    void            *m_hInactiveIcon;
    MTH3D_tdstVector m_stIconBasePoint;
};

class CORBButtonSet
{
public:
    NET_M_NewDelete
    CORBButtonSet(int lId, int lDisc);
    virtual ~CORBButtonSet();
    CORBButton *fn_poAddButton(int lId);
    bool              fn_bRemoveButton(int lId);
    CORBButton *fn_poGetFirstButton(void);
    CORBButton *fn_poGetNextButton(void);
    CORBButton *fn_poGetPreviousButton(void);
    CORBButton *fn_poGetCurrentButton(void);
    CORBButton *fn_poGetLastButton(void);
    int                                      m_lId;
    int                                      m_lDisc;
    float                                    m_xAngle;
    float                                    m_xStartAngle;
    HIE_tdxHandleToSuperObject               m_hSeparator;
    CUnknownList<CORBButton *>           m_oButtons;
    CUnknownList<CORBButton *>::iterator m_oIt;
};

class CORBDisc
{
public:
    NET_M_NewDelete
    CORBDisc(int lId, int lOrbit);
    virtual ~CORBDisc();
    CORBButtonSet *fn_poAddButtonSet(int lId);
    bool              fn_bRemoveButtonSet(int lId);
    CORBButtonSet *fn_poGetFirstButtonSet(void);
    CORBButtonSet *fn_poGetNextButtonSet(void);
    CORBButtonSet *fn_poGetPreviousButtonSet(void);
    CORBButtonSet *fn_poGetCurrentButtonSet(void);
    CORBButtonSet *fn_poGetLastButtonSet(void);
    void              fn_vUpdate(void);
    int                                      m_lId;
    int                                      m_lOrbit;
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

class CORBOrbit
{
public:
    NET_M_NewDelete
    CORBOrbit(int lId, int lPage);
    virtual ~CORBOrbit();
    CORBDisc *fn_poAddDisc(int lId);
    bool              fn_bRemoveDisc(int lId);
    CORBDisc *fn_poGetFirstDisc(void);
    CORBDisc *fn_poGetNextDisc(void);
    CORBDisc *fn_poGetPreviousDisc(void);
    CORBDisc *fn_poGetCurrentDisc(void);
    CORBDisc *fn_poGetLastDisc(void);
    void              fn_vUpdate(void);
    int                                      m_lId;
    int                                      m_lPage;
    int                                      m_lData;
    float                                    m_xData;
    CUnknownList<CORBDisc *>           m_oDiscs;
    CUnknownList<CORBDisc *>::iterator m_oIt;
};

class CORBPage
{
public:
    NET_M_NewDelete
    CORBPage(int lId, int lBackPage);
    virtual ~CORBPage();
    CORBOrbit *fn_poAddOrbit(int lId);
    bool              fn_bRemoveOrbit(int lId);
    void              fn_vUpdate(void);
    int               m_lId;
    int               m_lBackPage;
    char             *m_szName;
    void             *m_hCamera;
    void             *m_hTarget;
    void             *m_hCenter;
    void             *m_hSide;
    CORBOrbit *m_poOrbit;
};

class CORBWindow
{
public:
    NET_M_NewDelete
    CORBWindow(int lId);
    virtual ~CORBWindow();
    void fn_vSetStatusFlag(unsigned char ucFlag);
    void fn_vResetStatusFlag(unsigned char ucFlag);
    int              m_lId;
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
    bool fn_bAddPage(int lId, int lBackPage);
    bool fn_bRemovePage(int lId);
    bool fn_bAddWindow(int lId);
    bool fn_bRemoveWindow(int lId);
    bool fn_bAddOrbit(int lId);
    bool fn_bRemoveOrbit(int lId);
    bool fn_bAddDisc(int lId);
    bool fn_bRemoveDisc(int lId);
    bool fn_bAddButtonSet(int lId);
    bool fn_bRemoveButtonSet(int lId);
    bool fn_bAddButton(int lId);
    bool fn_bRemoveButton(int lId);
    bool fn_bAddCenterButton(int lId);
    bool fn_bRemoveCenterButton(int lId);
    bool fn_bSetCurrentPage(int lId);
    bool fn_bSetCurrentWindow(int lId);
    bool fn_bSetCurrentOrbit(int lId);
    bool fn_bSetCurrentDisc(int lId);
    bool fn_bSetCurrentButtonSet(int lId);
    bool fn_bSetCurrentButton(int lId);
    HIE_tdxHandleToSuperObject fn_hGetRemovedObject(void);
    CORBWindow *fn_poGetFirstWindow(void);
    CORBWindow *fn_poGetNextWindow(void);
    CORBWindow *fn_poGetPreviousWindow(void);
    CORBWindow *fn_poGetLastWindow(void);
    CNetMap<int, CORBPage *>      m_oPages;
    CNetMap<int, CORBOrbit *>      m_oOrbits;
    CNetMap<int, CORBDisc *>      m_oDiscs;
    CNetMap<int, CORBButtonSet *>      m_oButtonSets;
    CNetMap<int, CORBButton *>      m_oButtons;
    CNetMap<int, CORBWindow *>      m_oWindows;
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
    int                                      m_lModifier4;
    int                                      m_lModifier5;
    unsigned int                             m_ulFrame;
};

class CORBSameId
{
public:
    CORBSameId(int lId) : m_lId(lId) {}
    template <class T> bool operator()(T *po_Element) const { return po_Element->m_lId == m_lId; }
    int m_lId;
};

extern CORBMenu *ORB_g_poMenu;

#endif
