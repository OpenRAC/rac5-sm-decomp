/* RAC5 role
 * Symbol: BLOOM_Upsample__FP12RenderTargetT0Ui
 * Name: BLOOM_Upsample
 * Kind: recovered
 * Subsystem: Graphics / Bloom
 * Confidence: high
 * Behavior: Draws the first render target over the second one, stretched by
 *   the whole-number ratio of their widths. It selects the first target as the
 *   texture, sets the blend state from the third argument, opens a new
 *   display-list packet, selects the second target as the output, and draws
 *   one textured rectangle per 64-pixel source column from right to left.
 * Evidence: The boot symbol table names this address.
 *   VRAM_RenderFrom__FP12RenderTargetb and VRAM_RenderTo__FP12RenderTargetUi
 *   take the two targets, and UTIL_DrawTexturedRect__FssssffffUiUi receives x,
 *   width and texture coordinates that follow from the column. What the blend
 *   word means beyond its place in the upper half of the state is not
 *   established.
 * Scope: SCUS_976.15, BOOT 0x01E7D960, one placement
 */

/* USA boot 0x01E7D960, 444 bytes. */
typedef struct RenderTarget {
    int unk0;
    int unk4;
    unsigned short width;
    unsigned short height;
} RenderTarget;

typedef struct {
    int pad0;
    unsigned int *cur;
    unsigned int *tag;
} DLIB_DISPLIST;

extern DLIB_DISPLIST *display_list_current;
extern char g_cntTag[];
extern float halfOffset;
extern unsigned short upsampleXOff;
extern void *memcpy(void *, const void *, unsigned int);
extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *target, int flag);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *target, unsigned int flags);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *list, unsigned long state);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short x, short y, short w, short h, float u0, float v0, float u1, float v1,
                                                 unsigned int color, unsigned int z);

static inline void NewPacket(DLIB_DISPLIST *list)
{
    unsigned int *header;

    memcpy(list->tag, g_cntTag, 16);
    header = list->cur;
    header[0] = 0;
    header[1] = 0;
    header[2] = 0;
    header[3] = 0x13000000;
    list->cur += 4;
    *(short *)list->tag = 1;
    list->tag = list->cur;
    list->cur += 4;
}

/* Statement macro: steps to the column on the left. */
#define PREVIOUS_COLUMN(column) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 41 of 111 words differ */ \
        (column)--;             \
    } while (0)

void BLOOM_Upsample__FP12RenderTargetT0Ui(RenderTarget *src, RenderTarget *dst, unsigned int blend)
{
    DLIB_DISPLIST *list = display_list_current;
    unsigned int column = src->width;
    unsigned short ratio = dst->width / column;

    column /= 64;
    VRAM_RenderFrom__FP12RenderTargetb(src, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, ((unsigned long)blend << 32) | 0x68);
    NewPacket(list);
    VRAM_RenderTo__FP12RenderTargetUi(dst, 0);
    PREVIOUS_COLUMN(column);
    for (; (int)column >= 0; column--) {
        UTIL_DrawTexturedRect__FssssffffUiUi(upsampleXOff + (int)column * (ratio << 6), 0, ratio << 6, dst->height,
                                             halfOffset + (int)column * 64, halfOffset,
                                             halfOffset + 64.0f + (int)column * 64, halfOffset + src->height,
                                             0xFFFFFFFF, 0x00FFFFFF);
    }
}
