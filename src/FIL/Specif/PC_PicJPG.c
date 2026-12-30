#include "FIL/Specif/PC_MemFile.h"
#include <setjmp.h>
#include "FIL/Specif/PC_Picture.h"
#include "GLI/Memory.h"

#include <jpeglib.h>
#include "FIL/Specif/PC_PicJPG.h"
#include <limits.h>
#include <stdio.h>
#include <string.h>

struct my_error_mgr
{
    struct jpeg_error_mgr pub;
    jmp_buf setjmp_buffer;
};

typedef struct FIL_tdstJPG_
{
    struct my_error_mgr jerr;
    struct jpeg_decompress_struct dinfo;
    struct jpeg_compress_struct cinfo;
    unsigned char *image_data;
} FIL_tdstJPG;

/* 0x0044BF20 */
void FIL_fn_vSaveJPG(char *p_szFileName, FIL_tdstGF *p_stGF)
{
    FIL_tdstJPG stJpg;
    FIL_tdstMemFile stFile;
    JSAMPROW row_pointer[1];
    int row_stride;

    FIL_fn_bValidatePath(p_szFileName);
    FIL_fn_vOpenMemFile(&stFile, p_szFileName, "wb", 0);
    if (stFile.p_vCurrent)
    {
        FIL_fn_vSwapRedAndBlue(p_stGF);
        stJpg.cinfo.err = jpeg_std_error(&stJpg.jerr.pub);
        jpeg_create_compress(&stJpg.cinfo);
        jpeg_stdio_dest(&stJpg.cinfo, (FILE *)stFile.p_vCurrent);
        stJpg.cinfo.image_width = p_stGF->lWidth;
        stJpg.cinfo.image_height = p_stGF->lHeight;
        stJpg.cinfo.input_components = 3;
        stJpg.cinfo.in_color_space = JCS_RGB;
        jpeg_set_defaults(&stJpg.cinfo);
        jpeg_start_compress(&stJpg.cinfo, TRUE);
        row_stride = p_stGF->lWidth * 3;
        while (stJpg.cinfo.next_scanline < stJpg.cinfo.image_height)
        {
            row_pointer[0] = &p_stGF->p_ucBitMap[stJpg.cinfo.next_scanline * row_stride];
            jpeg_write_scanlines(&stJpg.cinfo, row_pointer, 1);
        }
        jpeg_finish_compress(&stJpg.cinfo);
        jpeg_destroy_compress(&stJpg.cinfo);
        FIL_fn_vCloseMemFile(&stFile);
        FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}

/* 0x0044C070 */
void FIL_fn_vJPGErrorExit(j_common_ptr cinfo)
{
    struct my_error_mgr *myerr = (struct my_error_mgr *)cinfo->err;

    longjmp(myerr->setjmp_buffer, 1);
}

/* 0x0044C090 */
void FIL_fn_vLoadJPG(char *p_szPath, char *p_szFileName, FIL_tdstGF *p_stGF)
{
    char szFileName[260];
    FIL_tdstJPG stJpg;
    FIL_tdstMemFile stFile;
    JSAMPARRAY buffer;
    int row_stride;

    if (p_szFileName)
    {
        if (p_szPath && *p_szPath)
            sprintf(szFileName, "%s\\%s", p_szPath, p_szFileName);
        else
            sprintf(szFileName, "%s", p_szFileName);
        FIL_fn_vOpenMemFile(&stFile, szFileName, "rb", 0);
    }
    else
        FIL_fn_vOpenMemFile(&stFile, p_szPath, "", 1);
    stJpg.image_data = NULL;
    p_stGF->p_ucBitMap = NULL;
    p_stGF->ucNbLevels = 0;
    p_stGF->ucBytesPerPixel = 0;
    p_stGF->lWidth = 0;
    p_stGF->lHeight = 0;
    p_stGF->lFormat = 0;
    if (stFile.p_vCurrent)
    {
        stJpg.dinfo.err = jpeg_std_error(&stJpg.jerr.pub);
        stJpg.jerr.pub.error_exit = FIL_fn_vJPGErrorExit;
        if (!setjmp(stJpg.jerr.setjmp_buffer))
        {
            jpeg_create_decompress(&stJpg.dinfo);
            if (stFile.bInMemory)
                jpeg_mem_src(&stJpg.dinfo, (unsigned char *)stFile.p_vCurrent, LONG_MAX);   /* nobody knows the length */
            else
                jpeg_stdio_src(&stJpg.dinfo, (FILE *)stFile.p_vCurrent);
            if (jpeg_read_header(&stJpg.dinfo, TRUE))
            {
                if (stJpg.jerr.pub.num_warnings)
                {
                    jpeg_destroy_decompress(&stJpg.dinfo);
                    FIL_fn_vCloseMemFile(&stFile);
                    return;
                }
                jpeg_start_decompress(&stJpg.dinfo);
                p_stGF->ucBytesPerPixel = stJpg.dinfo.output_components;
                p_stGF->lWidth = stJpg.dinfo.image_width;
                p_stGF->lHeight = stJpg.dinfo.image_height;
                p_stGF->lFormat = 0x378;
                stJpg.image_data = (unsigned char *)HMU_fn_p_vMalloc(stJpg.dinfo.image_height * stJpg.dinfo.image_width * stJpg.dinfo.output_components, 1);
                row_stride = stJpg.dinfo.output_width * stJpg.dinfo.output_components;
                buffer = (*stJpg.dinfo.mem->alloc_sarray)((j_common_ptr)&stJpg.dinfo, JPOOL_IMAGE, row_stride, 1);
                if (stJpg.image_data && buffer)
                {
                    while (stJpg.dinfo.output_scanline < stJpg.dinfo.output_height)
                    {
                        jpeg_read_scanlines(&stJpg.dinfo, buffer, 1);
                        memcpy(stJpg.image_data + (stJpg.dinfo.output_scanline - 1) * row_stride, buffer[0], row_stride);
                    }
                }
            }
        }
        jpeg_destroy_decompress(&stJpg.dinfo);
        FIL_fn_vCloseMemFile(&stFile);
        p_stGF->p_ucBitMap = stJpg.image_data;
        if (stJpg.image_data)
            FIL_fn_vSwapRedAndBlue(p_stGF);
    }
}
