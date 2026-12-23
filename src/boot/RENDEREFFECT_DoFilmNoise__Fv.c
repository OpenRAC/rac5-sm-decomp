/* RAC5 role
 * Symbol: RENDEREFFECT_DoFilmNoise__Fv
 * Name: RENDEREFFECT_DoFilmNoise
 * Kind: recovered
 * Subsystem: Graphics / Screen effects
 * Confidence: high
 * Behavior: Draws film noise over the whole screen: four vertical lines and
 *   five random strands. The first call fills the large strand and all four
 *   lines with random values. Every call then renews one of the four strands
 *   and one line, and once in sixteen calls the large strand is created anew
 *   or removed. All lines drift sideways by a random whole step, all strands
 *   are shaken, and the render state and the matrix are restored at the end.
 * Evidence: The boot symbol table names this address, g_PUBES, g_MONSTERPUBE
 *   and g_VLINES. The body calls GenerateNewPube, JigglePube, DrawPube and
 *   DrawVLINE, and every random value comes from rand. D_01EF10F4 is the
 *   first-call flag; the code clears it after the setup. The setup counts to 4
 *   without a loop body, so its strand index lands on the large strand behind
 *   the four.
 * Scope: SCUS_976.15, BOOT 0x01E80A00, one placement
 */

/* USA boot 0x01E80A00, 1948 bytes. */
typedef struct {
    unsigned int words[4];
} PacketWords;

typedef struct {
    int unknown_00;
    unsigned int *cursor;
    unsigned int *tag;
} DLIB_DISPLIST;

typedef struct {
    float values[16];
} MATRIX4;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 start;
    VEC3 end;
    unsigned int color;
} VLINES;

typedef struct {
    unsigned int count;
    float speed;
    char pad[8];
    VEC3 pts[40];
} PUBE;

extern PacketWords g_cntTag;
extern DLIB_DISPLIST *g_displist;
extern PUBE g_PUBES[4];
extern PUBE g_MONSTERPUBE;
extern VLINES g_VLINES[4];
extern unsigned char D_01EF10F4;

extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern void GenerateNewPube__FP4PUBEUiUif(PUBE *, unsigned int, unsigned int, float);
extern void JigglePube__FP4PUBE(PUBE *);
extern void DrawPube__FP4PUBE(PUBE *);
extern void DrawVLINE__FP6VLINES(VLINES *);
extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(MATRIX4 *);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const MATRIX4 *);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void UTIL_SetupTextureState__Fv(void);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);
extern void Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(int);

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

void RENDEREFFECT_DoFilmNoise__Fv(void)
{
    MATRIX4 matrix;
    MATRIX4 previous;
    DLIB_DISPLIST *list;
    unsigned int i;

    memset(&matrix, 0, sizeof(matrix));
    matrix.values[12] = 1792.0f;
    matrix.values[13] = 1840.0f;
    matrix.values[0] = 1.0f;
    matrix.values[5] = 1.0f;
    matrix.values[10] = 1.0f;
    matrix.values[15] = 1.0f;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&previous);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&matrix);
    UpdateMatrix__Q34scee3Psp3Gumv();

    list = g_displist;
    UTIL_SetupTextureState__Fv();
    EndBlock(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);

    if (D_01EF10F4) {
        /* The game counts to 4 without a loop body, so the call below fills the strand after the four, g_MONSTERPUBE. */
        for (i = 0; i < 4; i++)
            ;
        GenerateNewPube__FP4PUBEUiUif(&g_PUBES[i], rand() % 32 + 8, 12, 10000.0f);
        for (i = 0; i < 4; i++) {
            unsigned int x = (rand() >> 4) % 512;
            unsigned char gray;
            unsigned int alpha;

            g_VLINES[i].start.x = x;
            g_VLINES[i].start.y = 0.0f;
            g_VLINES[i].start.z = 0.0f;
            g_VLINES[i].end.x = x;
            g_VLINES[i].end.y = 416.0f;
            g_VLINES[i].end.z = 0.0f;
            gray = (rand() >> 4) % 255;
            alpha = 0;
            if (((rand() >> 4) & 7) == 0)
                alpha = (rand() >> 4) % 128 + 32;
            g_VLINES[i].color = gray | (gray << 8) | (gray << 16) | (alpha << 24);
        }
        D_01EF10F4 = 0;
    }

    {
        unsigned int strand = (rand() >> 4) % 4;

        GenerateNewPube__FP4PUBEUiUif(&g_PUBES[strand], rand() % 32 + 8, 12, 10000.0f);
    }
    i = (rand() >> 4) % 4;
    {
        unsigned int x = (rand() >> 4) % 512;
        unsigned char gray;
        unsigned char alpha;

        g_VLINES[i].start.x = x;
        g_VLINES[i].start.y = 0.0f;
        g_VLINES[i].start.z = 0.0f;
        g_VLINES[i].end.x = x;
        g_VLINES[i].end.y = 416.0f;
        g_VLINES[i].end.z = 0.0f;
        gray = (rand() >> 4) % 255;
        alpha = 0;
        if (((rand() >> 4) & 7) == 0)
            alpha = (rand() >> 4) % 64 + 32;
        g_VLINES[i].color = gray | (gray << 8) | (gray << 16) | (alpha << 24);
    }

    if (((rand() >> 4) & 15) == 0) {
        if (g_MONSTERPUBE.count == 0) {
            unsigned int kink = rand() % 32 + 12;
            unsigned int length = rand() % 32 + 32;

            GenerateNewPube__FP4PUBEUiUif(&g_MONSTERPUBE, kink, length, 10000.0f);
        } else {
            g_MONSTERPUBE.count = 0;
        }
    }

    Enable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(4);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(1);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(10);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(11);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(12);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(13);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(14);
    Disable__Q34scee3Psp2GuQ44scee3Psp2Gu13EFunctionName(9);

    for (i = 0; i < 4; i++) {
        float drift = (short)((float)((rand() >> 4) % 200 - 100) / 50.0f);

        g_VLINES[i].start.x += drift;
        g_VLINES[i].end.x += drift;
        DrawVLINE__FP6VLINES(&g_VLINES[i]);
    }
    for (i = 0; i < 4; i++) {
        JigglePube__FP4PUBE(&g_PUBES[i]);
        DrawPube__FP4PUBE(&g_PUBES[i]);
    }
    JigglePube__FP4PUBE(&g_MONSTERPUBE);
    DrawPube__FP4PUBE(&g_MONSTERPUBE);

    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    EndBlock(list);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&previous);
    UpdateMatrix__Q34scee3Psp3Gumv();
}
