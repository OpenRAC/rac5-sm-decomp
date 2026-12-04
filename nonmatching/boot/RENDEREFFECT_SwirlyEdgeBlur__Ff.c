/* USA boot 0x01E7F7F0. Isolated gnu-ee-trial/ps2eeas body 3568 bytes.
 * First differing word at +0x50.
 * Recover the shared row temporaries of the two vertices and compare generated
 * unsigned-to-float conversions and packet stores.
 */
/* SCUS_976.15 edge blur grid with feedback displacement. */
typedef struct {
    float m[16];
} MATRIX4;

typedef struct {
    float s;
    float t;
    float q;
    unsigned int unused_word;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} WAVY_VERT_PS2;

typedef struct DLIB_DISPLIST {
    unsigned int unknown;
    unsigned int *current;
    unsigned int *tag;
    unsigned char fields0c[0x18];
    WAVY_VERT_PS2 *vertices;
} DLIB_DISPLIST;

typedef struct {
    unsigned int words[4];
} PacketTag;

typedef struct RenderTarget {
    unsigned int field00;
    unsigned int address;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    float x;
    float y;
} Offset;

extern RenderTarget gRT_FrontBuffer;
extern RenderTarget gRT_BackBuffer;
extern DLIB_DISPLIST *g_displist;
extern const PacketTag g_cntTag;
extern unsigned char D_01EF10E8;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern float g_RENDEREFFECT_SWIRLY_InnerRadius;
extern float g_RENDEREFFECT_SWIRLY_InvFalloff;
extern float D_01EF1064;
extern float D_01EF1068;
extern float D_01EF106C;
extern float D_01EF1070;
extern float D_01EF1074;
extern float D_01EF1078;
extern float D_01EF107C;
extern float D_01EF1080;
extern float D_01EF1084;
extern float D_01EF1088;
extern float D_01EF108C;
extern float D_01EF10EC;
extern float D_01EF10F0;
extern const float D_01F74758[128];
extern const unsigned char D_01F740A0[35][49];
extern Offset D_01F70B08[35][49];

extern void *memset(void *, int, unsigned int);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(MATRIX4 *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void SYSTEM_SetDepthWrite__Fb(unsigned char);
extern void SYSTEM_SetDepthTestMode__FbUi(unsigned char, unsigned int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(unsigned char, unsigned char, unsigned int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, unsigned char, unsigned char);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, unsigned char);
extern unsigned int fptoui(float);
extern void DrawReferencedStripData__FUiP13WAVY_VERT_PS2(unsigned int, WAVY_VERT_PS2 *);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(int, int);

static __inline__ void start_packet(DLIB_DISPLIST *list)
{
    unsigned int *command;

    *(PacketTag *)list->tag = g_cntTag;
    command = list->current;
    command[3] = 0x13000000;
    command[0] = 0;
    command[1] = 0;
    command[2] = 0;
    list->current += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->current;
    list->current += 4;
}

static __inline__ void make_vertex(WAVY_VERT_PS2 *vertex, unsigned int x, unsigned int y,
                                   unsigned int width, unsigned int height, float step_x, float step_y)
{
    float edge = D_01F740A0[y][x];
    unsigned int alpha = 0;

    vertex->s = (float)((int)((float)x * (float)width * (1.0f / 48.0f)) & 0xffff) + 0.5f;
    vertex->t = (float)((int)((float)y * (float)height * (1.0f / 34.0f)) & 0xffff) + 0.5f;
    vertex->q = 1.0f;
    if (g_RENDEREFFECT_SWIRLY_InnerRadius <= edge)
        alpha = (int)((edge - g_RENDEREFFECT_SWIRLY_InnerRadius) *
                      g_RENDEREFFECT_SWIRLY_InvFalloff) & 0xffff;
    alpha >>= 1;
    if (alpha > 128)
        alpha = 128;
    vertex->red = 128.0f;
    vertex->green = 128.0f;
    vertex->blue = 128.0f;
    vertex->alpha = alpha;
    vertex->x = -D_01EF1064 + (float)x * step_x + D_01F70B08[y][x].x;
    vertex->y = -D_01EF1064 + (float)y * step_y + D_01F70B08[y][x].y;
    if (x == 0 && vertex->x > 0.0f)
        vertex->x = 0.0f;
    if (x == 48 && vertex->x < 512.0f)
        vertex->x = 512.0f;
    if (y == 0 && vertex->y > 0.0f)
        vertex->y = 0.0f;
    if (y == 34 && vertex->y < 416.0f)
        vertex->y = 416.0f;
    vertex->z = 0.0f;
    vertex->w = 1.0f;
}

void RENDEREFFECT_SwirlyEdgeBlur__Ff(float phase)
{
    MATRIX4 strip_matrix;
    MATRIX4 screen_matrix;
    MATRIX4 saved_matrix;
    DLIB_DISPLIST *list;
    unsigned short saved_height;
    unsigned int x;
    unsigned int y;
    float phase_x0;
    float phase_x1;
    float phase_y0;
    float phase_y1;
    const float table_scale = 20.3718318939209f;
    const float inv_columns = 1.0f / 48.0f;
    const float inv_rows = 1.0f / 34.0f;

    if (!D_01EF10E8 || !g_RENDEREFFECT_SWIRLY_Active)
        return;

    memset(&strip_matrix, 0, sizeof strip_matrix);
    strip_matrix.m[0] = 1.0f;
    strip_matrix.m[5] = 1.0f;
    strip_matrix.m[10] = 1.0f;
    strip_matrix.m[12] = 1792.0f;
    strip_matrix.m[13] = 1840.0f;
    strip_matrix.m[15] = 1.0f;
    memset(&saved_matrix, 0, sizeof saved_matrix);
    saved_matrix.m[0] = 1.0f;
    saved_matrix.m[5] = 1.0f;
    saved_matrix.m[10] = 1.0f;
    saved_matrix.m[12] = 2048.0f - (float)(gRT_FrontBuffer.width >> 1);
    saved_matrix.m[13] = (float)(2048 - (gRT_FrontBuffer.height >> 1));
    saved_matrix.m[15] = 1.0f;
    screen_matrix = saved_matrix;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved_matrix);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&screen_matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();

    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 5);
    list = g_displist;
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x48);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_FrontBuffer, 0);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list,
        ((unsigned long)gRT_FrontBuffer.width << 16) | ((unsigned long)gRT_FrontBuffer.height << 48), 0x40);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    VRAM_RenderTo__FP12RenderTargetUi(&gRT_BackBuffer, 0);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x01a0000002000000UL, 0x40);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&strip_matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();

    saved_height = gRT_FrontBuffer.height;
    gRT_FrontBuffer.height = 512;
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_FrontBuffer, 0);
    phase_x0 = phase * D_01EF1070;
    phase_x1 = phase * D_01EF1078;
    phase_y0 = phase * D_01EF1080;
    phase_y1 = phase * D_01EF1088;
    gRT_FrontBuffer.height = saved_height;
    for (y = 0; y < 35; ++y) {
        for (x = 0; x < 49; ++x) {
            unsigned int a = fptoui((phase_x0 + D_01EF10EC + (float)x * D_01EF1074) *
                                    table_scale + 32.0f);
            unsigned int b = fptoui((phase_x1 + (float)y * D_01EF107C) * table_scale);
            unsigned int c = fptoui((phase_y0 + D_01EF10F0 + (float)y * D_01EF1084) * table_scale);
            unsigned int d = fptoui((phase_y1 + (float)x * D_01EF108C) * table_scale + 32.0f);
            D_01EF10EC = D_01EF1068 * (D_01F74758[a & 127] + D_01F74758[b & 127]);
            D_01EF10F0 = D_01EF106C * (D_01F74758[c & 127] + D_01F74758[d & 127]);
            D_01F70B08[y][x].x = D_01EF10EC;
            D_01F70B08[y][x].y = D_01EF10F0;
        }
    }
    for (x = 0; x < 48; ++x) {
        WAVY_VERT_PS2 *strip = (WAVY_VERT_PS2 *)((unsigned int)list->vertices - 70 * sizeof *strip);
        unsigned int width;
        unsigned int height;
        float step_x;
        float step_y;

        list->vertices = strip;
        if (!strip)
            return;
        width = gRT_FrontBuffer.width;
        height = gRT_FrontBuffer.height;
        step_y = (D_01EF1064 + D_01EF1064 + 416.0f) * inv_rows;
        step_x = (D_01EF1064 + D_01EF1064 + 512.0f) * inv_columns;
        for (y = 0; y < 35; ++y) {
            make_vertex(&strip[y * 2], x, y, width, height, step_x, step_y);
            make_vertex(&strip[y * 2 + 1], x + 1, y, width, height, step_x, step_y);
        }
        DrawReferencedStripData__FUiP13WAVY_VERT_PS2(70, strip);
    }

    start_packet(list);
    start_packet(list);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011UL);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    start_packet(list);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&saved_matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();
    gRT_FrontBuffer.height = saved_height;
}
