#include "NET/netgame.hpp"

int                          gs_iNbPlayerResults = 0;
ExtAlloc::map<tString, int> *g_poPlayerResultNames = NULL;

/* 0x004AAD20 */
clPlayerResult::~clPlayerResult()
{
    delete m_poData;
    gs_iNbPlayerResults--;
    if (gs_iNbPlayerResults == 0)
    {
        if (g_poPlayerResultNames)
        {
            delete g_poPlayerResultNames;
            g_poPlayerResultNames = NULL;
        }
    }
}
