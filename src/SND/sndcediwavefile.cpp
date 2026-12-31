#include "SND/sndcwavresdata.hpp"
#include <stdio.h>

using namespace usnd;

/* 0x00487860 */
usnd::CEdiWaveFile::CCueDescriptor::CCueDescriptor(void) : m_p_stText(NULL)
{
}

/* 0x004878D0 */
usnd::CEdiWaveFile::CCueDescriptor::~CCueDescriptor()
{
    if (m_p_stText)
        delete m_p_stText;
}

/* 0x00487930 */
usnd::CEdiWaveFile::CEdiWaveFile(void)
    : m_iFormatSize(0), m_uiSize(0), m_pvData(NULL), m_uiDataPos(0), m_iNbCues(0), m_p_stFormat(NULL), m_poCues(NULL)
{
}

/* 0x004879B0 */
usnd::CEdiWaveFile::~CEdiWaveFile()
{
    if (m_p_stFormat)
    {
        usnd_free(m_p_stFormat);
        m_p_stFormat = NULL;
        m_iFormatSize = 0;
    }
    if (m_poCues)
    {
        delete [] m_poCues;
        m_poCues = NULL;
    }
    m_oMarkers.clear();
}

/* 0x00487B90 */
bool usnd::CEdiWaveFile::fv_bRead(const sstring &ro_Name, bool bLoad)
{
    CStdFileSrcFlow o_Flow;

    if (!o_Flow.f_bOpen(ro_Name.c_str()))
    {
        char szText[2048];

        sprintf(szText, "Error in CWaveFile f_vRead() : %s can't be opened", ro_Name.c_str());
        return false;
    }
    if (!fv_bReadFromFlow(o_Flow, bLoad))
    {
        char szText[2048];

        sprintf(szText, "Error in CWaveFile f_vRead() : %s can't be read from", ro_Name.c_str());
        return false;
    }
    return true;
}

/* 0x00487C80 */
unsigned int usnd::CEdiWaveFile::f_uiReadPaddingBytes(CSrcFlow &ro_Flow)
{
    unsigned int uiPadding = ro_Flow.fv_uiGetPos() % 2;

    if (uiPadding == 0)
        return 0;
    uiPadding = 2 - uiPadding;
    ro_Flow.fv_uiSetPos(uiPadding, CFlow::E_Current);
    return uiPadding;
}

/* 0x00487CD0 */
void usnd::CEdiWaveFile::f_vReinit(void)
{
    if (m_p_stFormat)
    {
        usnd_free(m_p_stFormat);
        m_p_stFormat = NULL;
        m_iFormatSize = 0;
    }
    if (m_poCues)
    {
        delete [] m_poCues;
        m_poCues = NULL;
    }
    m_oMarkers.clear();
    fv_vFreeData();
}

/* what consists of 4-byte numbers */
static unsigned int fs_uiReadNumbers(CSrcFlow &ro_Flow, void *pv_Data, unsigned int uiSize)
{
    unsigned int uiRead = ro_Flow.fv_uiRead(pv_Data, 1, uiSize);

    FIL_fn_vConvertNumbers(pv_Data, 4, uiSize / 4);
    return uiRead;
}

static void fs_vWriteNumbers(CDestFlow &ro_Flow, const void *pv_Data, unsigned int uiSize)
{
    for (unsigned int ui = 0; ui < uiSize / 4; ui++)
        WriteToFlow(ro_Flow, ((const unsigned int *)pv_Data)[ui]);
}

static void fs_vConvertFormat(tdstWaveFormat *p_stFormat)
{
    FIL_fn_vConvertNumbers(&p_stFormat->m_uwFormat, 2, 2);
    FIL_fn_vConvertNumbers(&p_stFormat->m_uiFrequency, 4, 2);
    FIL_fn_vConvertNumbers(&p_stFormat->m_uwNbBlockBytes, 2, 2);
}

static void fs_vConvertText(tdstLabeledText *p_stText)
{
    FIL_fn_vConvertNumbers(&p_stText->m_uiCueId, 4, 3);
    FIL_fn_vConvertNumbers(&p_stText->m_uwCountry, 2, 4);
}

/* 0x00487D80 */
static char gs_szCueText[256];

bool usnd::CEdiWaveFile::fv_bReadFromFlow(CSrcFlow &ro_Flow, bool bLoad)
{
    tdstRiffHeader st_Header;
    tdstRiffChunk  st_Chunk;
    unsigned int   uiPos;

    f_vReinit();
    m_oMarkers.clear();
    fs_uiReadNumbers(ro_Flow, &st_Header, sizeof(st_Header));
    if (st_Header.m_uiId != 'FFIR')
        return false;
    if (st_Header.m_uiType != 'EVAW')
        return false;
    uiPos = 4;
    while (uiPos < st_Header.m_iSize)
    {
        uiPos += fs_uiReadNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
        switch (st_Chunk.m_uiId)
        {
        case ' tmf':
            m_iFormatSize = st_Chunk.m_iSize;
            m_p_stFormat = (tdstWaveFormat *)usnd_malloc(m_iFormatSize);
            ro_Flow.fv_uiRead(m_p_stFormat, m_iFormatSize, 1);
            fs_vConvertFormat(m_p_stFormat);
            uiPos += st_Chunk.m_iSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        case 'atad':
            m_uiSize = st_Chunk.m_iSize;
            m_uiDataPos = uiPos + 8;
            ro_Flow.fv_uiSetPos(st_Chunk.m_iSize, CFlow::E_Current);
            uiPos += st_Chunk.m_iSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        case 'xtad':
            uiPos += fs_uiReadNumbers(ro_Flow, &m_uiSize, sizeof(m_uiSize));
            uiPos += fs_uiReadNumbers(ro_Flow, &m_uiDataPos, sizeof(m_uiDataPos));
            break;
        case ' euc':
        {
            uiPos += fs_uiReadNumbers(ro_Flow, &m_iNbCues, sizeof(m_iNbCues));
            m_poCues = new CCueDescriptor[m_iNbCues];
            for (int i = 0; i < m_iNbCues; i++)
                uiPos += fs_uiReadNumbers(ro_Flow, &m_poCues[i].m_stCue, sizeof(tdstCuePoint));
            break;
        }
        case 'TSIL':
        {
            unsigned int uiType;

            uiPos += fs_uiReadNumbers(ro_Flow, &uiType, sizeof(uiType));
            break;
        }
        case 'txtl':
        {
            tdstLabeledText *p_stText = new tdstLabeledText;

            uiPos += ro_Flow.fv_uiRead(p_stText, 1, sizeof(tdstLabeledText));
            fs_vConvertText(p_stText);
            m_poCues[p_stText->m_uiCueId - 1].m_p_stText = p_stText;
            break;
        }
        case 'lbal':
        {
            unsigned int uiCueId;

            uiPos += fs_uiReadNumbers(ro_Flow, &uiCueId, sizeof(uiCueId));

            CCueDescriptor &ro_Cue = m_poCues[uiCueId - 1];

            if (st_Chunk.m_iSize % 2)
                st_Chunk.m_iSize++;
            uiPos += ro_Flow.fv_uiRead(gs_szCueText, 1, st_Chunk.m_iSize - 4);
            ro_Cue.m_oLabel = gs_szCueText;
            m_oMarkers.insert(spair<const unsigned int, sstring>(ro_Cue.m_stCue.m_uiSampleOffset, ro_Cue.m_oLabel));
            break;
        }
        default:
            ro_Flow.fv_uiSetPos(st_Chunk.m_iSize, CFlow::E_Current);
            uiPos += st_Chunk.m_iSize;
            uiPos += f_uiReadPaddingBytes(ro_Flow);
            break;
        }
    }
    return true;
}

/* 0x00488290 */
void usnd::CEdiWaveFile::fv_vWriteToFlow(CDestFlow &ro_Flow)
{
    tdstRiffHeader st_Header;
    tdstRiffChunk  st_Chunk;

    st_Header.m_uiId = 'FFIR';
    st_Header.m_iSize = m_iFormatSize + 12;
    if (m_pvData)
        st_Header.m_iSize += m_uiSize + 8;
    else
        st_Header.m_iSize += 12;
    st_Header.m_iSize += f_uiGetMarkerInfoSize(true);
    if (st_Header.m_iSize % 2)
        st_Header.m_iSize++;
    st_Header.m_uiType = 'EVAW';
    fs_vWriteNumbers(ro_Flow, &st_Header, sizeof(st_Header));
    st_Chunk.m_uiId = ' tmf';
    st_Chunk.m_iSize = m_iFormatSize;
    fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
    fs_vConvertFormat(m_p_stFormat);
    ro_Flow.fv_uiWrite(m_p_stFormat, m_iFormatSize, 1);
    fs_vConvertFormat(m_p_stFormat);
    if (m_pvData)
    {
        st_Chunk.m_uiId = 'atad';
        st_Chunk.m_iSize = m_uiSize;
        fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
        ro_Flow.fv_uiWrite(m_pvData, m_uiSize, 1);
    }
    else
    {
        st_Chunk.m_uiId = 'xtad';
        st_Chunk.m_iSize = 8;
        fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
        fs_vWriteNumbers(ro_Flow, &m_uiSize, sizeof(m_uiSize));
        fs_vWriteNumbers(ro_Flow, &m_uiDataPos, sizeof(m_uiDataPos));
    }
    if (m_poCues)
        f_vWriteMarkerInfo(ro_Flow);
}

/* 0x004883F0 */
void usnd::CEdiWaveFile::f_vWriteMarkerInfo(CDestFlow &ro_Flow)
{
    if (m_poCues)
    {
        tdstRiffChunk st_Chunk;
        unsigned int  i;

        st_Chunk.m_uiId = ' euc';
        st_Chunk.m_iSize = m_iNbCues * sizeof(tdstCuePoint) + 4;
        fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
        fs_vWriteNumbers(ro_Flow, &m_iNbCues, sizeof(m_iNbCues));
        for (i = 0; i < m_iNbCues; i++)
            fs_vWriteNumbers(ro_Flow, &m_poCues[i].m_stCue, sizeof(tdstCuePoint));
        st_Chunk.m_iSize = f_uiGetMarkerInfoSize(false);
        st_Chunk.m_uiId = 'TSIL';
        fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
        st_Chunk.m_uiId = 'ltda';
        fs_vWriteNumbers(ro_Flow, &st_Chunk.m_uiId, sizeof(st_Chunk.m_uiId));
        for (i = 0; i < m_iNbCues; i++)
        {
            CCueDescriptor &ro_Cue = m_poCues[i];

            if (ro_Cue.m_p_stText)
            {
                st_Chunk.m_iSize = sizeof(tdstLabeledText);
                st_Chunk.m_uiId = 'txtl';
                fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
                fs_vConvertText(ro_Cue.m_p_stText);
                ro_Flow.fv_uiWrite(ro_Cue.m_p_stText, sizeof(tdstLabeledText), 1);
                fs_vConvertText(ro_Cue.m_p_stText);
            }
        }
        for (i = 0; i < m_iNbCues; i++)
        {
            CCueDescriptor &ro_Cue = m_poCues[i];

            st_Chunk.m_iSize = ro_Cue.m_oLabel.size() + 5;
            st_Chunk.m_uiId = 'lbal';
            fs_vWriteNumbers(ro_Flow, &st_Chunk, sizeof(st_Chunk));
            st_Chunk.m_uiId = i + 1;
            fs_vWriteNumbers(ro_Flow, &st_Chunk.m_uiId, sizeof(st_Chunk.m_uiId));
            ro_Flow.fv_uiWrite(ro_Cue.m_oLabel.c_str(), ro_Cue.m_oLabel.size() + 1, 1);
            if (st_Chunk.m_iSize % 2)
                WriteToFlow(ro_Flow, (char)st_Chunk.m_uiId);
        }
        if (st_Chunk.m_iSize % 2)
            WriteToFlow(ro_Flow, (char)st_Chunk.m_uiId);
    }
}

/* 0x004885F0 */
unsigned int usnd::CEdiWaveFile::f_uiGetMarkerInfoSize(bool bWithCues)
{
    if (m_poCues == NULL)
        return 0;
    unsigned int uiSize = 0;
    {
        unsigned int i;

        if (bWithCues)
            uiSize = m_iNbCues * sizeof(tdstCuePoint) + 20;
        uiSize += 4;
        for (i = 0; i < m_iNbCues; i++)
        {
            if (m_poCues[i].m_p_stText)
                uiSize += 28;
        }
        for (i = 0; i < m_iNbCues; i++)
        {
            uiSize += m_poCues[i].m_oLabel.size() + 13;
            if (uiSize % 2)
                uiSize++;
        }
    }
    return uiSize;
}
