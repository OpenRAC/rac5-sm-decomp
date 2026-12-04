/* USA boot 0x01E7DB20. Apply four horizontal and four vertical bloom taps.
 * gnu-ee-trial with pinned. 920/928 linked bytes.
 * First differing word at +0x1C. Recover the tile-counter and display-list pointer lifetimes with the exact blur-offset pool held fixed.
 */
typedef struct RenderTarget {
    unsigned int field00;
    unsigned int field04;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct DLIB_DISPLIST DLIB_DISPLIST;

typedef struct {
    float x;
    float y;
} BlurOffset;

extern DLIB_DISPLIST *g_displist;
extern float blurHalfOffset;
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *, int);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *, unsigned int);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *, unsigned long);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short, short, short, short,
    float, float, float, float, unsigned int, unsigned int);

void BLOOM_BlurHV__FP12RenderTargetUi(RenderTarget *target, unsigned int color)
{
    DLIB_DISPLIST *list = g_displist;
    unsigned int tiles = target->width >> 5;
    unsigned int tap;

    VRAM_RenderFrom__FP12RenderTargetb(target, 0);
    VRAM_RenderTo__FP12RenderTargetUi(target, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, ((unsigned long)(color >> 25) << 32) | 0x68);
    {
        const BlurOffset offsets[] = {
            {-2, 0}, {-1, 0}, {1, 0}, {2, 0},
            {0, -2}, {0, -1}, {0, 1}, {0, 2}
        };

        for (tap = 0; tap < 8; ++tap) {
            unsigned int row;
            if (tap == 4) {
                dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
                dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3F);
                dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
            }
            for (row = 0; row < tiles; ++row) {
                unsigned int col;
                for (col = 0; col < tiles; ++col) {
                    unsigned int x = col * 32;
                    unsigned int y = row * 32;
                    UTIL_DrawTexturedRect__FssssffffUiUi(
                        (short)(x + offsets[tap].x), (short)(y + offsets[tap].y), 32, 32,
                        blurHalfOffset + x, blurHalfOffset + y,
                        (blurHalfOffset + 32.0f) + x, (blurHalfOffset + 32.0f) + y,
                        0xFFFFFFFF, 0x00FFFFFF);
                }
            }
        }
    }

    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3F);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
}
