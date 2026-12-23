/* RAC5 role
 * Symbol: BLOOM_Downsample__FP12RenderTargetT0
 * Name: BLOOM_Downsample
 * Kind: recovered
 * Subsystem: Graphics / Bloom
 * Confidence: high
 * Behavior: Draws the first render target into the second one at half width.
 *   It selects the first target as texture and the second as destination,
 *   starts a new display-list packet, enables alpha test and blending, clears
 *   the destination with one black rectangle per 64-pixel column, and then
 *   draws every 64-pixel source column as a 32-pixel textured rectangle. It
 *   ends with a texture flush.
 * Evidence: The boot symbol table names this address, and RENDEREFFECT_Bloom
 *   calls it. VRAM_RenderFrom__FP12RenderTargetb and
 *   VRAM_RenderTo__FP12RenderTargetUi take the two targets, and the last write
 *   goes to graphics register 0x3F, the texture flush register. The exact
 *   meaning of the blend state 0xA8 is not verified.
 * Scope: SCUS_976.15, BOOT 0x01E7D6D8, one placement
 */

/* USA boot 0x01E7D6D8, 644 bytes. */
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
    unsigned int words[4];
} PacketTag;

extern DLIB_DISPLIST *display_list_current;
extern const PacketTag g_cntTag;
extern float halfOffset2;

extern void VRAM_RenderFrom__FP12RenderTargetb(RenderTarget *target, int flag);
extern void VRAM_RenderTo__FP12RenderTargetUi(RenderTarget *target, unsigned int flags);
extern void dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(DLIB_DISPLIST *list, unsigned long state);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int enable, int method, unsigned int ref);
extern void SYSTEM_SetBlendEnabled__Fb(int enable);
extern void UTIL_DrawFlatShadedRect__FssssUiUi(short x, short y, short w, short h,
                                               unsigned int color, unsigned int z);
extern void UTIL_DrawTexturedRect__FssssffffUiUi(short x, short y, short w, short h, float u0,
                                                 float v0, float u1, float v1, unsigned int color,
                                                 unsigned int z);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *list,
                                                               unsigned long data,
                                                               unsigned long reg);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);

static inline void StartPacket(DLIB_DISPLIST *list)
{
    unsigned int *command;

    *(PacketTag *)list->tag = g_cntTag;
    command = list->current;
    command[0] = 0;
    command[1] = 0;
    command[2] = 0;
    command[3] = 0x13000000;
    list->current += 4;
    *(unsigned short *)list->tag = 1;
    list->tag = list->current;
    list->current += 4;
}

/* Statement macro: one black rectangle for every 64-pixel column of the target. */
#define CLEAR_COLUMNS(target)                                                         \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes longer */ \
        unsigned int column;                                                          \
                                                                                      \
        for (column = 0; column < (target)->width / 64; column++)                     \
            UTIL_DrawFlatShadedRect__FssssUiUi(0, 0, 64, (target)->height, 0xFF000000, \
                                               0x00FFFFFF);                           \
    } while (0)

void BLOOM_Downsample__FP12RenderTargetT0(RenderTarget *src, RenderTarget *dst)
{
    DLIB_DISPLIST *list = display_list_current;
    unsigned int columns = src->width / 64;
    unsigned int i;

    VRAM_RenderFrom__FP12RenderTargetb(src, 0);
    dlib_displist_set_blend_state__FP13DLIB_DISPLISTUl(list, (0x40UL << 32) | 0xA8);
    StartPacket(list);
    VRAM_RenderTo__FP12RenderTargetUi(dst, 0);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 1);
    SYSTEM_SetBlendEnabled__Fb(1);
    CLEAR_COLUMNS(dst);
    for (i = 0; i < columns; i++) {
        UTIL_DrawTexturedRect__FssssffffUiUi(i * 32, 0, 32, dst->height, halfOffset2 + i * 64,
                                             halfOffset2 + 0.0f, halfOffset2 + 64.0f + i * 64,
                                             halfOffset2 + src->height, 0xFFFFFFFF, 0x00FFFFFF);
    }
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 1, 0x3F);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
}
