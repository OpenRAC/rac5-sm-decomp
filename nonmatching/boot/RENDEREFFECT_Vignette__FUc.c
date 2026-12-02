/* USA boot 0x01E7F0F0. Draw four mirrored panels and restore the matrix.
 * gnu-ee-trial with pinned. 1044/1040 linked bytes.
 * First differing word at +0x0. Recover matrix stack alignment and the packet-opening helper layout.
 */
typedef struct {
    unsigned int words[4];
} PacketWords;

typedef struct {
    int unknown_00;
    unsigned int *cursor;
    unsigned int *tag;
} DLIB_DISPLIST;

extern PacketWords g_cntTag;

static inline void start_packet(DLIB_DISPLIST *list)
{
    unsigned int *header;

    *(PacketWords *)list->tag = g_cntTag;
    header = list->cursor;
    header[3] = 0x13000000;
    header[0] = 0;
    header[1] = 0;
    header[2] = 0;
    list->cursor += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->cursor;
    list->cursor += 4;
}

typedef struct {
    float values[16];
} MATRIX4;

extern DLIB_DISPLIST *g_displist;
extern unsigned int g_VignetteHandle;
extern unsigned int VignetteTexture_Size;
extern const unsigned char VignetteTexture_Data[];
extern int TEXMGR_LoadTextureFromMemory__FPCUcUibN22P29tTEXMGR_ALPHA_COLOR_TOLERANCE(
    const unsigned char *, unsigned int, int, int, int, int);
extern void TEXMGR_SetCurrent__FUi(unsigned int);
extern void *memset(void *, int, unsigned int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(MATRIX4 *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void UTIL_SetupTextureState__Fv(void);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void SYSTEM_SetBlendEnabled__Fb(int);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, unsigned char, unsigned int);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, int, int);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short, short, short, short,
    float, float, float, float, unsigned int, unsigned int);

void RENDEREFFECT_Vignette__FUc(unsigned char opacity)
{
    MATRIX4 matrix;
    MATRIX4 previous;
    DLIB_DISPLIST *list;
    unsigned int color;
    float low = 0.5f;
    float high = 128.5f;

    if (!opacity)
        return;
    if (g_VignetteHandle == 0xFFFFFFFFU)
        g_VignetteHandle = TEXMGR_LoadTextureFromMemory__FPCUcUibN22P29tTEXMGR_ALPHA_COLOR_TOLERANCE(
            VignetteTexture_Data, VignetteTexture_Size, 1, 0, 0, 0);
    TEXMGR_SetCurrent__FUi(g_VignetteHandle);
    memset(&matrix, 0, sizeof(matrix));
    matrix.values[12] = 1792.0f;
    matrix.values[13] = 1840.0f;
    matrix.values[15] = 1.0f;
    matrix.values[0] = 1.0f;
    matrix.values[5] = 1.0f;
    matrix.values[10] = 1.0f;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&previous);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();

    list = g_displist;
    UTIL_SetupTextureState__Fv();
    start_packet(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    SYSTEM_SetBlendEnabled__Fb(1);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);

    start_packet(list);
    color = (unsigned int)opacity | ((unsigned int)opacity << 8);
    color |= color << 16;
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 256, 208, low, low, high, high, color, 0);
    UTIL_DrawTexturedRect__FssssffffUiUi(256, 0, 256, 208, high, low, low, high, color, 0);
    UTIL_DrawTexturedRect__FssssffffUiUi(0, 208, 256, 208, low, high, high, low, color, 0);
    UTIL_DrawTexturedRect__FssssffffUiUi(256, 208, 256, 208, high, high, low, low, color, 0);

    start_packet(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011UL);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    start_packet(list);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&previous);
    UpdateMatrix__Q34scee3Psp3Gumv();
}
