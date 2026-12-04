/*
 * USA boot interval [0x01E7EDB0, 0x01E7F0EC).
 * The isolated SN link with pinned emits 828 of 828 body bytes.
 * 34 word positions differ, starting at +0x8.
 * Trace the packed color lifetime across packet submission and vertex writes
 * before revisiting register saves.
 */

/* Draw the inverse color overlay and restore the selected matrix. */
typedef struct MATRIX4 {
    float m[16];
} MATRIX4;

typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    unsigned int *start;
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

extern DLIB_DISPLIST *g_displist;
extern DLIB_GIFTAG g_cntTag;

extern void *memset(void *buffer, int value, unsigned int size);
extern void MatrixMode(int mode);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(MATRIX4 *matrix);
extern void LoadMatrix(const MATRIX4 *matrix);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void UTIL_SetupTextureState__Fv(void);
extern void dlib_displist_set_blend_state(DLIB_DISPLIST *dl, unsigned long state);
extern void SYSTEM_SetDepthWrite__Fb(unsigned char enable);
extern void SYSTEM_SetDepthTestMode__FbUi(unsigned char enable, unsigned int mode);
extern void UTIL_DrawFlatShadedRect(short x, short y, short width, short height,
                                   unsigned int color, unsigned int depth);

static __inline__ void emit_vif_flush(DLIB_DISPLIST *dl)
{
    unsigned int *packet;

    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    packet = dl->cur;
    packet[3] = 0x13000000;
    packet[1] = 0;
    packet[2] = 0;
    packet[0] = 0;
    dl->cur += 4;
    *(unsigned short *)dl->begin = 1;
    dl->begin = dl->cur;
    dl->cur += 4;
}

void RENDEREFFECT_Color__FUi(unsigned int color)
{
    MATRIX4 transform;
    MATRIX4 saved;
    DLIB_DISPLIST *dl;
    unsigned int stripe;
    unsigned int inverse;

    memset(&transform, 0, sizeof(transform));
    transform.m[12] = 1792.0f;
    transform.m[13] = 1840.0f;
    transform.m[0] = 1.0f;
    transform.m[5] = 1.0f;
    transform.m[10] = 1.0f;
    transform.m[15] = 1.0f;
    MatrixMode(5);
    StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&saved);
    LoadMatrix(&transform);
    UpdateMatrix__Q34scee3Psp3Gumv();

    dl = g_displist;
    UTIL_SetupTextureState__Fv();
    emit_vif_flush(dl);
    dlib_displist_set_blend_state(dl, 0x8000000081UL);
    SYSTEM_SetDepthWrite__Fb(0);
    SYSTEM_SetDepthTestMode__FbUi(0, 2);

    emit_vif_flush(dl);
    inverse = ((255U - color) & 255U) |
              (((255U - (color >> 8)) & 255U) << 8) |
              (((255U - (color >> 16)) & 255U) << 16) |
              ((255U - (color >> 24)) << 24);
    for (stripe = 0; stripe < 8; ++stripe) {
        UTIL_DrawFlatShadedRect(stripe * 64, 0, 64, 416, inverse, 0xFFFFFF);
    }

    emit_vif_flush(dl);
    dlib_displist_set_blend_state(dl, 0x8000000011UL);
    SYSTEM_SetDepthWrite__Fb(1);
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    emit_vif_flush(dl);

    LoadMatrix(&saved);
    UpdateMatrix__Q34scee3Psp3Gumv();
}
