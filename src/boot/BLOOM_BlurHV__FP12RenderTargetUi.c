/* RAC5 role
 * Symbol: BLOOM_BlurHV__FP12RenderTargetUi
 * Name: BLOOM_BlurHV
 * Kind: recovered
 * Subsystem: Graphics / Bloom
 * Confidence: high
 * Behavior: Blurs a render target in place. It draws the target onto itself
 *   eight times with 32-pixel tiles, first with four horizontal offsets of one
 *   or two pixels and then with four vertical ones, and flushes the texture
 *   cache between the two directions and at the end. The top bits of the color
 *   argument set the blend strength.
 * Evidence: The boot symbol table names this address, and RENDEREFFECT_Bloom
 *   calls it. VRAM_RenderFrom__FP12RenderTargetb and
 *   VRAM_RenderTo__FP12RenderTargetUi receive the same target, and a constant
 *   table holds the eight offsets. The array weights is unused; the retail
 *   frame reserves these 32 bytes, their name and type are inferred. The exact
 *   meaning of the blend state 0x68 is not verified.
 * Scope: SCUS_976.15, BOOT 0x01E7DB20, one placement
 */

/* USA boot 0x01E7DB20, 928 bytes. The array weights is unused: no
 * instruction touches 0x40(sp) to 0x5F(sp). Its name and type are inferred.
 */
typedef struct RenderTarget {
    unsigned int field00;
    unsigned int field04;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct DLIB_DISPLIST {
    unsigned int unknown;
    unsigned int *current;
    unsigned int *tag;
} DLIB_DISPLIST;

typedef struct {
    float x;
    float y;
} BlurOffset;

extern DLIB_DISPLIST *display_list_current;
extern float blurHalfOffset;

extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *target, int flag);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *target, unsigned int flags);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *list, unsigned long state);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short x, short y, short w, short h, float u0,
                                                 float v0, float u1, float v1, unsigned int color,
                                                 unsigned int z);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *list,
                                                               unsigned long data,
                                                               unsigned long reg);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);

static inline void FlushTexture(DLIB_DISPLIST *list)
{
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3F);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
}

/* Statement macro: makes the target the destination of the following draws. */
#define DRAW_INTO(target)                                    \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 21 of 232 words differ */ \
        VRAM_RenderTo__FP12RenderTargetUi(target, 0);        \
    } while (0)

void BLOOM_BlurHV__FP12RenderTargetUi(RenderTarget *target, unsigned int color)
{
    DLIB_DISPLIST *list = display_list_current;
    unsigned int tiles = target->width / 32;
    unsigned int row;
    unsigned int col;

    VRAM_RenderFrom__FP12RenderTargetb(target, 0);
    DRAW_INTO(target);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list,
                                                       ((unsigned long)(color >> 25) << 32) | 0x68);
    {
        unsigned int count = 8;
        unsigned int tap = 0;
        BlurOffset offsets[] = {
            {-2.0f, 0.0f}, {-1.0f, 0.0f}, {1.0f, 0.0f}, {2.0f, 0.0f},
            {0.0f, -2.0f}, {0.0f, -1.0f}, {0.0f, 1.0f}, {0.0f, 2.0f}
        };
        float weights[8]; /* unused; the retail frame reserves these 32 bytes */

        for (; tap < count; tap++) {
            if (tap == count / 2)
                FlushTexture(list);
            for (row = 0; row < tiles; row++) {
                for (col = 0; col < tiles; col++) {
                    UTIL_DrawTexturedRect__FssssffffUiUi(
                        col * 32 + offsets[tap].x, row * 32 + offsets[tap].y, 32, 32,
                        blurHalfOffset + col * 32, blurHalfOffset + row * 32,
                        blurHalfOffset + 32.0f + col * 32, blurHalfOffset + 32.0f + row * 32,
                        0xFFFFFFFF, 0x00FFFFFF);
                }
            }
        }
    }
    FlushTexture(list);
}
