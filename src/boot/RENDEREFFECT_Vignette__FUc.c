/* RAC5 role
 * Symbol: RENDEREFFECT_Vignette__FUc
 * Name: RENDEREFFECT_Vignette
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Darkens the edges of the screen with a vignette texture. An
 *   opacity of 0 draws nothing. The texture is loaded on first use, then drawn
 *   four times, once per quarter of the screen and mirrored so that the same
 *   corner points outward each time. All four color channels take the opacity.
 *   The blend, depth, clamp and matrix state is set for the effect and
 *   restored at the end.
 * Evidence: The boot symbol table names this address, g_VignetteHandle,
 *   VignetteTexture_Data and VignetteTexture_Size.
 *   TEXMGR_LoadTextureFromMemory returns the handle and UTIL_DrawTexturedRect
 *   draws each quarter. Level code imports the function and passes
 *   g_RENDEREFFECT_VIGNETTE_Intensity.
 * Scope: SCUS_976.15, BOOT 0x01E7F0F0, one placement
 */

/* USA boot 0x01E7F0F0, 1040 bytes. */
typedef struct {
    unsigned int words[4];
} PacketWords;

typedef struct {
    int unknown_00;
    unsigned int *cursor;
    unsigned int *tag;
} DLIB_DISPLIST;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 rows[4];
} MATRIX4;

extern PacketWords g_cntTag;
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
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short, short, short, short,
    float, float, float, float, unsigned int, unsigned int);

static inline void EndBlock(DLIB_DISPLIST *list)
{
    unsigned int *words;

    *(PacketWords *)list->tag = g_cntTag;
    words = list->cursor;
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0x13000000;
    list->cursor += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->cursor;
    list->cursor += 4;
}

void RENDEREFFECT_Vignette__FUc(unsigned char opacity)
{
    if (opacity) {
        DLIB_DISPLIST *list;
        unsigned int color;

        if (g_VignetteHandle == 0xFFFFFFFF)
            g_VignetteHandle = TEXMGR_LoadTextureFromMemory__FPCUcUibN22P29tTEXMGR_ALPHA_COLOR_TOLERANCE(
                VignetteTexture_Data, VignetteTexture_Size, 1, 0, 0, 0);
        TEXMGR_SetCurrent__FUi(g_VignetteHandle);
        {
            MATRIX4 matrix = {{
                {0.0f, 0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f, 0.0f},
                {0.0f, 0.0f, 0.0f, 0.0f},
                {1792.0f, 1840.0f, 0.0f, 0.0f}
            }};
            MATRIX4 previous;

            matrix.rows[0].x = 1.0f;
            matrix.rows[1].y = 1.0f;
            matrix.rows[2].z = 1.0f;
            matrix.rows[3].w = 1.0f;
            MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
            StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&previous);
            LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&matrix);
            UpdateMatrix__Q34scee3Psp3Gumv();

            list = g_displist;
            UTIL_SetupTextureState__Fv();
            EndBlock(list);
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
            SYSTEM_SetBlendEnabled__Fb(1);
            SYSTEM_SetDepthWrite__Fb(0);
            SYSTEM_SetDepthTestMode__FbUi(0, 2);
            SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
            dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
            EndBlock(list);

            color = opacity | (opacity << 8) | (opacity << 16) | (opacity << 24);
            UTIL_DrawTexturedRect__FssssffffUiUi(0, 0, 256, 208, 0.5f, 0.5f, 128.5f, 128.5f, color, 0);
            UTIL_DrawTexturedRect__FssssffffUiUi(256, 0, 256, 208, 128.5f, 0.5f, 0.5f, 128.5f, color, 0);
            UTIL_DrawTexturedRect__FssssffffUiUi(0, 208, 256, 208, 0.5f, 128.5f, 128.5f, 0.5f, color, 0);
            UTIL_DrawTexturedRect__FssssffffUiUi(256, 208, 256, 208, 128.5f, 128.5f, 0.5f, 0.5f, color, 0);

            EndBlock(list);
            dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011);
            SYSTEM_SetDepthWrite__Fb(1);
            SYSTEM_SetDepthTestMode__FbUi(1, 2);
            dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
            EndBlock(list);
            LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&previous);
            UpdateMatrix__Q34scee3Psp3Gumv();
        }
    }
}
