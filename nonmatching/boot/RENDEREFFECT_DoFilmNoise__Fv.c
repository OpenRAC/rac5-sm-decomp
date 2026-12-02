/* USA boot 0x01E80A00. Isolated gnu-ee-trial-divpad/ps2eeas body 1804 bytes.
 * First differing word at +0x10.
 * Recover the reused stack color and position lifetimes and check packet copy alignment against
 * DrawPube and DrawVLINE.
 */
/* SCUS_976.15 film-noise overlay. The initialization path updates the
 * large strand after advancing past all four ordinary strands. */
typedef struct DLIB_DISPLIST {
    unsigned int unknown;
    unsigned int *current;
    unsigned int *tag;
} DLIB_DISPLIST;

typedef struct {
    unsigned int words[4];
} PacketTag;

extern DLIB_DISPLIST *g_displist;
extern const PacketTag g_cntTag;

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

typedef struct { float x, y, z; } VEC3;
typedef struct { VEC3 start, end; unsigned int color; } VLINES;
typedef struct {
    unsigned int count;
    float length_factor;
    unsigned int field08;
    unsigned int field0c;
    VEC3 points[40];
} PUBE;
typedef struct { float row[4][4]; } MATRIX4;

extern PUBE g_PUBES[4], g_MONSTERPUBE;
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

static __inline__ void randomize_line(VLINES *line, int alpha_range)
{
    unsigned int gray;
    unsigned int alpha = 0;
    unsigned int x = (rand() >> 4) % 512;

    line->start.x = (float)x;
    line->start.y = 0.0f;
    line->start.z = 0.0f;
    line->end.x = (float)x;
    line->end.y = 416.0f;
    line->end.z = 0.0f;
    gray = ((rand() >> 4) % 255) & 255;
    if (!((rand() >> 4) & 7))
        alpha = ((rand() >> 4) % alpha_range + 32) & 255;
    line->color = gray | (gray << 8) | (gray << 16) | (alpha << 24);
}

void RENDEREFFECT_DoFilmNoise__Fv(void)
{
    MATRIX4 transform;
    MATRIX4 previous;
    DLIB_DISPLIST *list;
    unsigned int i, kink, length;

    memset(&transform, 0, sizeof(transform));
    transform.row[3][0] = 1792.0f;
    transform.row[3][1] = 1840.0f;
    transform.row[3][3] = 1.0f;
    transform.row[0][0] = 1.0f;
    transform.row[1][1] = 1.0f;
    transform.row[2][2] = 1.0f;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&previous);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&transform);
    UpdateMatrix__Q34scee3Psp3Gumv();
    list = g_displist;
    UTIL_SetupTextureState__Fv();
    start_packet(list);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x44);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);

    if (D_01EF10F4) {
        GenerateNewPube__FP4PUBEUiUif(&g_MONSTERPUBE, rand() % 32 + 8, 12, 10000.0f);
        for (i = 0; i < 4; ++i)
            randomize_line(&g_VLINES[i], 128);
        D_01EF10F4 = 0;
    }
    i = (rand() >> 4) % 4;
    kink = rand() % 32 + 8;
    GenerateNewPube__FP4PUBEUiUif(&g_PUBES[i], kink, 12, 10000.0f);
    i = (rand() >> 4) % 4;
    randomize_line(&g_VLINES[i], 64);
    if (!((rand() >> 4) & 15)) {
        if (g_MONSTERPUBE.count == 0) {
            kink = rand() % 32 + 12;
            length = rand() % 32 + 32;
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

    for (i = 0; i < 4; ++i) {
        float drift = (float)(short)(int)((float)((rand() >> 4) % 200 - 100) / 50.0f);
        g_VLINES[i].end.x += drift;
        g_VLINES[i].start.x += drift;
        DrawVLINE__FP6VLINES(&g_VLINES[i]);
    }
    for (i = 0; i < 4; ++i) {
        JigglePube__FP4PUBE(&g_PUBES[i]);
        DrawPube__FP4PUBE(&g_PUBES[i]);
    }
    JigglePube__FP4PUBE(&g_MONSTERPUBE);
    DrawPube__FP4PUBE(&g_MONSTERPUBE);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, 0x8000000011UL);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    start_packet(list);
    LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(&previous);
    UpdateMatrix__Q34scee3Psp3Gumv();
}
