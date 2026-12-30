#include "SND/sndrestype.hpp"

using namespace usnd;

/* 0x0048E170 */
usnd::CCmdDescr::CCmdDescr(unsigned int uiId, const sstring &ro_Declaration, bool bPrivate)
    : m_uiId(uiId), m_oDeclaration(ro_Declaration), m_bPrivate(bPrivate)
{
}

/* 0x0048E2B0 */
usnd::CCmdDescr::CCmdDescr(const CCmdDescr &ro_Command)
    : m_uiId(ro_Command.m_uiId), m_oDeclaration(ro_Command.m_oDeclaration), m_bPrivate(ro_Command.m_bPrivate)
{
}

/* 0x00482550 */
usnd::CCmdInterface::CCmdInterface(const sstring &ro_Name) : m_oName(ro_Name)
{
}

/* 0x00482660 */
void usnd::CCmdInterface::f_vAddCommand(unsigned int uiId, const sstring &ro_Declaration, bool bPrivate)
{
    CCmdDescr o_Command(uiId, ro_Declaration, bPrivate);

    f_vInsertCommand(o_Command);
}

/* 0x004826E0 */
void usnd::CCmdInterface::f_vInsertInterface(const CCmdInterface &ro_Interface)
{
    CCmdDescrList o_Commands;

    ro_Interface.f_vGetPublicCommands(o_Commands);
    ro_Interface.f_vGetPrivateCommands(o_Commands);
    for (CCmdDescrList::iterator it = o_Commands.begin(); it != o_Commands.end(); it++)
    {
        const CCmdDescr *po_Command = *it;

        f_vInsertCommand(*po_Command);
    }
    m_oInterfaces[ro_Interface.m_oName] = &ro_Interface;
    CCmdInterfacePtrMap::iterator itSub = ro_Interface.m_oInterfaces.begin();

    while (itSub != ro_Interface.m_oInterfaces.end())
    {
        const CCmdInterface *po_Sub = (*itSub).second;

        m_oSubInterfaces[po_Sub->m_oName] = po_Sub;
        itSub++;
    }
}

/* 0x004828E0 */
void usnd::CCmdInterface::f_vInsertCommand(const CCmdDescr &ro_Command)
{
    m_oCommands.insert(spair<const unsigned int, CCmdDescr>(ro_Command.f_uiGetId(), ro_Command));
}

/* 0x00482A00 */
void usnd::CCmdInterface::f_vGetPublicCommands(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (!ro_Command.f_bIsPrivate())
            ro_List.push_back(&ro_Command);
    }
}

/* 0x00482A80 */
void usnd::CCmdInterface::f_vGetPrivateCommands(CCmdDescrList &ro_List) const
{
    for (CCmdDescrMap::iterator it = m_oCommands.begin(); it != m_oCommands.end(); it++)
    {
        const CCmdDescr &ro_Command = (*it).second;

        if (ro_Command.f_bIsPrivate())
            ro_List.push_back(&ro_Command);
    }
}

/* 0x00482B00 */
const CCmdInterface *usnd::CCmdInterface::f_poFindInterface(const sstring &ro_Name) const
{
    if (m_oName == ro_Name)
        return this;

    CCmdInterfacePtrMap::iterator it;

    it = m_oInterfaces.find(ro_Name);
    if (it != m_oInterfaces.end())
        return (*it).second;
    it = m_oSubInterfaces.find(ro_Name);
    if (it != m_oSubInterfaces.end())
        return (*it).second;
    return 0;
}
