/* RAC5 role
 * Symbol: RENDEREFFECT_SwirlyEdgeBlur__Ff
 * Name: RENDEREFFECT_SwirlyEdgeBlur
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Redraws the finished frame through a grid of 48 by 34 cells
 *   whose points move on sine waves, so that the edges of the picture swim. It
 *   returns at once when the effect is off. Otherwise it computes one offset
 *   per grid point from the given phase and the wave settings, and draws the
 *   front buffer into the back buffer as 48 vertical strips; the alpha of a
 *   point grows with its table value beyond the inner radius, so the middle
 *   stays sharp. At the end it restores the matrix, the blend state and the
 *   height of the front buffer.
 * Evidence: The boot symbol table names this function,
 *   g_RENDEREFFECT_SWIRLY_Active, g_RENDEREFFECT_SWIRLY_InnerRadius,
 *   g_RENDEREFFECT_SWIRLY_InvFalloff and the callees, among them
 *   DrawReferencedStripData__FUiP13WAVY_VERT_PS2. RENDEREFFECT_Init__Fv fills
 *   the table D_01F740A0 with the distances from the center of the screen and
 *   D_01F74758 with one sine period.
 * Scope: SCUS_976.15, BOOT 0x01E7F7F0, one placement
 */

/* USA boot 0x01E7F7F0, 3208 bytes. */
typedef struct {
    unsigned int words[4];
} PacketWords;

typedef struct {
    float s;
    float t;
    float q;
    unsigned int unknown_0c;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} WAVY_VERT_PS2;

typedef struct {
    int unknown_00;
    unsigned int *cursor;
    unsigned int *tag;
    int unknown_0c[6];
    WAVY_VERT_PS2 *vertices;
} DLIB_DISPLIST;

/* Rows, or all sixteen values in one array. */
struct MATRIX4 {
    union {
        float m[4][4];
        float values[16];
    };
};

typedef struct {
    float x;
    float y;
} GridOffset;

typedef struct {
    unsigned int unknown_00;
    unsigned int address;
    unsigned short width;
    unsigned short height;
} RenderTarget;

#define GRID_COLUMNS 48
#define GRID_ROWS 34

extern "C" {
extern const PacketWords g_cntTag;
extern DLIB_DISPLIST *g_displist;
extern RenderTarget gRT_FrontBuffer;
extern RenderTarget gRT_BackBuffer;
extern unsigned char D_01EF10E8;
extern unsigned char g_RENDEREFFECT_SWIRLY_Active;
extern struct {
    float value;
} g_RENDEREFFECT_SWIRLY_InnerRadius;
extern struct {
    float value;
} g_RENDEREFFECT_SWIRLY_InvFalloff;
extern struct {
    float value;
} D_01EF1064;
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
extern float D_01F74758[128];
extern unsigned char D_01F740A0[(GRID_ROWS + 1) * (GRID_COLUMNS + 1)];
extern GridOffset D_01F70B08[(GRID_ROWS + 1) * (GRID_COLUMNS + 1)];

extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(MATRIX4 *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, unsigned char, unsigned int);
extern void TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(int, int);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void DrawReferencedStripData__FUiP13WAVY_VERT_PS2(unsigned int, WAVY_VERT_PS2 *);

}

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

extern "C" void RENDEREFFECT_SwirlyEdgeBlur__Ff(float phase)
{
    DLIB_DISPLIST *list;
    unsigned short height;
    unsigned int row;
    unsigned int column;
    unsigned int x;
    unsigned int y;
    float phase_x_column;
    float phase_x_row;
    float phase_y_row;
    float phase_y_column;

    if (!D_01EF10E8 || !g_RENDEREFFECT_SWIRLY_Active)
        return;

    MATRIX4 effect = {{{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 1792.0f, 1840.0f, 0.0f, 1.0f }
    }}};
    MATRIX4 screen = {{{
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 2048.0f - (gRT_FrontBuffer.width >> 1), 2048 - (gRT_FrontBuffer.height >> 1), 0.0f, 1.0f }
    }}};
    MATRIX4 previous;

    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&previous);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&screen);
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
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, (512ul << 16) | (416ul << 48), 0x40);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 1, 1);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&effect);
    UpdateMatrix__Q34scee3Psp3Gumv();

    height = gRT_FrontBuffer.height;
    gRT_FrontBuffer.height = 512;
    VRAM_RenderFrom__FP12RenderTargetb(&gRT_FrontBuffer, 0);
    gRT_FrontBuffer.height = height;

    phase_x_column = phase * D_01EF1070;
    phase_x_row = phase * D_01EF1078;
    phase_y_row = phase * D_01EF1080;
    phase_y_column = phase * D_01EF1088;
    for (row = 0; row < GRID_ROWS + 1; row++) {
        for (column = 0; column < GRID_COLUMNS + 1; column++) {
            unsigned int x_column = (unsigned int)((phase_x_column + D_01EF10EC + column * D_01EF1074) * 20.3718318939209f + 32.0f);
            unsigned int x_row = (unsigned int)((phase_x_row + row * D_01EF107C) * 20.3718318939209f);
            unsigned int y_row = (unsigned int)((phase_y_row + D_01EF10F0 + row * D_01EF1084) * 20.3718318939209f);
            unsigned int y_column = (unsigned int)((phase_y_column + column * D_01EF108C) * 20.3718318939209f + 32.0f);

            x_column &= 127;
            x_row &= 127;
            y_row &= 127;
            y_column &= 127;
            D_01EF10EC = D_01EF1068 * (D_01F74758[x_column] + D_01F74758[x_row]);
            D_01EF10F0 = D_01EF106C * (D_01F74758[y_row] + D_01F74758[y_column]);
            D_01F70B08[row * (GRID_COLUMNS + 1) + column].x = D_01EF10EC;
            D_01F70B08[row * (GRID_COLUMNS + 1) + column].y = D_01EF10F0;
        }
    }

    for (x = 0; x < GRID_COLUMNS; x++) {
        WAVY_VERT_PS2 *strip;
        WAVY_VERT_PS2 *vertex;
        unsigned short target_width;
        unsigned short target_height;
        float grid_width;
        float grid_height;
        float step_s;
        float step_t;
        float step_x;
        float step_y;

        strip = (WAVY_VERT_PS2 *)((unsigned int)list->vertices - 2 * (GRID_ROWS + 1) * sizeof(WAVY_VERT_PS2));
        list->vertices = strip;
        if (!strip)
            return;

        grid_width = 512.0f + D_01EF1064.value * 2.0f;
        grid_height = 416.0f + D_01EF1064.value * 2.0f;
        target_width = gRT_FrontBuffer.width;
        step_x = grid_width * (1.0f / GRID_COLUMNS);
        step_y = grid_height * (1.0f / GRID_ROWS);
        step_s = target_width * (1.0f / GRID_COLUMNS);
        target_height = gRT_FrontBuffer.height;
        step_t = target_height * (1.0f / GRID_ROWS);
        vertex = strip;
        for (y = 0; y < GRID_ROWS + 1; y++) {
            unsigned int index;
            unsigned int next_column;
            float edge;
            unsigned short alpha;

            index = x + y * (GRID_COLUMNS + 1);
            vertex->s = (unsigned short)(x * step_s) + 0.5f;
            vertex->t = (unsigned short)(y * step_t) + 0.5f;
            vertex->q = 1.0f;
            edge = D_01F740A0[index];
            if (edge < g_RENDEREFFECT_SWIRLY_InnerRadius.value)
                alpha = 0;
            else
                alpha = (edge - g_RENDEREFFECT_SWIRLY_InnerRadius.value) * g_RENDEREFFECT_SWIRLY_InvFalloff.value;
            alpha >>= 1;
            if (alpha > 128)
                alpha = 128;
            vertex->red = 128.0f;
            vertex->green = 128.0f;
            vertex->blue = 128.0f;
            vertex->alpha = alpha;
            vertex->x = -D_01EF1064.value + x * step_x + D_01F70B08[index].x;
            vertex->y = -D_01EF1064.value + y * step_y + D_01F70B08[index].y;
            if (x == 0 && vertex->x > 0.0f)
                vertex->x = 0.0f;
            if (y == 0 && vertex->y > 0.0f)
                vertex->y = 0.0f;
            if (y == GRID_ROWS && vertex->y < 416.0f)
                vertex->y = 416.0f;
            vertex->z = 0.0f;
            vertex->w = 1.0f;
            vertex++;

            vertex->s = (unsigned short)((x + 1) * step_s) + 0.5f;
            vertex->t = (unsigned short)(y * step_t) + 0.5f;
            vertex->q = 1.0f;
            next_column = y * (GRID_COLUMNS + 1) + 1;
            index = x + next_column;
            edge = D_01F740A0[index];
            if (edge < g_RENDEREFFECT_SWIRLY_InnerRadius.value)
                alpha = 0;
            else
                alpha = (edge - g_RENDEREFFECT_SWIRLY_InnerRadius.value) * g_RENDEREFFECT_SWIRLY_InvFalloff.value;
            alpha >>= 1;
            if (alpha > 128)
                alpha = 128;
            vertex->red = 128.0f;
            vertex->green = 128.0f;
            vertex->blue = 128.0f;
            vertex->alpha = alpha;
            vertex->x = -D_01EF1064.value + (x + 1) * step_x + D_01F70B08[index].x;
            vertex->y = -D_01EF1064.value + y * step_y + D_01F70B08[index].y;
            vertex->z = 0.0f;
            vertex->w = 1.0f;
            if (x == GRID_COLUMNS - 1 && vertex->x < 512.0f)
                vertex->x = 512.0f;
            if (y == 0 && vertex->y > 0.0f)
                vertex->y = 0.0f;
            if (y == GRID_ROWS && vertex->y < 416.0f)
                vertex->y = 416.0f;
            vertex++;
        }
        DrawReferencedStripData__FUiP13WAVY_VERT_PS2(2 * (GRID_ROWS + 1), strip);
    }

    EndBlock(list);
    EndBlock(list);
    TexFunc__Q34scee3Psp2GuQ44scee3Psp2Gu16ETextureFunctionQ44scee3Psp2Gu22ETextureColorComponent(0, 1);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    dlib_displist_set_tex_clamp__FP13DLIB_DISPLISTbT1(list, 0, 0);
    EndBlock(list);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&previous);
    UpdateMatrix__Q34scee3Psp3Gumv();
    gRT_FrontBuffer.height = height;
}
