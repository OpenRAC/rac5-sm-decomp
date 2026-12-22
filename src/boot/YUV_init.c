/* RAC5 role
 * Symbol: YUV_init
 * Name: YUV_init
 * Kind: recovered
 * Subsystem: RAD video / Color conversion
 * Confidence: high
 * Behavior: Prepares the tables that convert video frames to RGB. Sets the
 *   channel shifts of the packed output format, builds the luma and clamp
 *   tables when the format or key changes, and builds the four chroma tables
 *   once.
 * Evidence: The boot symbol table names this address. pushmalloc and popmalloc
 *   supply the tables, and FreeYUVGlobalMemory releases them. Formats 8 and 9
 *   use shifts of 0, 5, 10 and 3.
 * Scope: SCUS_976.15, BOOT 0x01EACB10, one placement
 */

/* USA boot 0x01EACB10, 1544 bytes. The table pointers are the only members of
 * small records, so the loops read them again after each store.
 */
typedef struct {
    int value;
    /* Each channel shift occupies its own eight-byte data slot. */
    unsigned char padding[4];
} ChannelShift;

typedef struct { ChannelShift slots[6]; } ChannelShifts;

extern ChannelShifts yuv_channel_shifts __asm__("D_01EFC0A0");
extern int yuv_global_a_key, yuv_global_b_key;
extern int yuv_tables_ready __asm__("D_01EFC0DC");
typedef struct { int *ytable; } YTable;
extern YTable YT __asm__("ytable");
typedef struct { int *p; } PtrBox;
typedef struct { int **p; } PtrPtrBox;
extern PtrPtrBox CY __asm__("clamp_ytable");
extern PtrBox CT __asm__("clamptable");
extern PtrBox BR __asm__("clamp_r");
extern PtrBox BG __asm__("clamp_g");
extern PtrBox BB __asm__("clamp_b");
#define ytable YT.ytable
#define YR BR.p
#define YG BG.p
#define YB BB.p
extern int YUVTables[4][256];

extern void pushmalloc(void *result, unsigned int bytes);
extern void *popmalloc(unsigned int bytes);

void YUV_init(int format)
{
    int color_key = yuv_global_a_key;
    int luma_key = yuv_global_b_key;
    int i, cap;

    switch (format) {
    case 8:
    case 9: {
        ChannelShift *s = yuv_channel_shifts.slots;
        cap = 3;
        s[1].value = 5;
        color_key = format;
        s[3].value = cap;
        s[0].value = 0;
        s[4].value = cap;
        s[5].value = cap;
        s[2].value = 10;
        break;
    }
    default:
        luma_key = 1;
        yuv_channel_shifts.slots[0].value = 0;
        yuv_channel_shifts.slots[3].value = 0;
        yuv_channel_shifts.slots[4].value = 0;
        yuv_channel_shifts.slots[1].value = 0;
        yuv_channel_shifts.slots[5].value = 0;
        yuv_channel_shifts.slots[2].value = 0;
    }

    if (yuv_global_a_key != color_key) {
        if (!ytable) {
            pushmalloc(&BR.p, 0xC20);
            pushmalloc(&BG.p, 0xC20);
            pushmalloc(&BB.p, 0xC20);
            ytable = popmalloc(0x420);
        }
        if (yuv_global_a_key == -1) {
            for (i = 0; i < 17; ++i)
                ytable[i] = 0;
            for (i = 17; i < 235; ++i) {
                ytable[i] = (i - 16) * 32173 / 32768;
            }
            for (i = 235; i < 256; ++i)
                ytable[i] = 255;
        }

        for (i = 0; i < 256; ++i)
            YR[i] = 0;
        for (i = 0; i < 256; ++i)
            YR[256 + i] = (i >> yuv_channel_shifts.slots[3].value) << yuv_channel_shifts.slots[0].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[3].value)) - 1) << yuv_channel_shifts.slots[0].value;
        for (i = 0; i < 256; ++i)
            YR[512 + i] = cap;

        for (i = 0; i < 256; ++i)
            YG[i] = 0;
        for (i = 0; i < 256; ++i)
            YG[256 + i] = (i >> yuv_channel_shifts.slots[4].value) << yuv_channel_shifts.slots[1].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[4].value)) - 1) << yuv_channel_shifts.slots[1].value;
        for (i = 0; i < 256; ++i)
            YG[512 + i] = cap;

        for (i = 0; i < 256; ++i)
            YB[i] = 0;
        for (i = 0; i < 256; ++i)
            YB[256 + i] = (i >> yuv_channel_shifts.slots[5].value) << yuv_channel_shifts.slots[2].value;
        cap = ((1 << (8 - yuv_channel_shifts.slots[5].value)) - 1) << yuv_channel_shifts.slots[2].value;
        for (i = 0; i < 256; ++i)
            YB[512 + i] = cap;

        yuv_global_a_key = color_key;
    }

    if (yuv_global_b_key != luma_key) {
        if (!CT.p) {
            pushmalloc(&CY.p, 0x420);
            CT.p = popmalloc(0xC20);
        }
        for (i = 0; i < 256; ++i) {
            cap = ((i - 16) * 38146 + 16383) / 32768;
            CT.p[i] = 0;
            CT.p[256 + i] = i;
            CT.p[512 + i] = 255;
            CY.p[i] = CT.p + 256 + cap;
        }
        yuv_global_b_key = luma_key;
    }

    if (!yuv_tables_ready) {
        for (i = 0; i < 256; ++i)
            YUVTables[1][i] = -((i - 128) * 26656 / 32768);
        for (i = 0; i < 256; ++i)
            YUVTables[2][i] = -((i - 128) * 12827 / 32768);
        for (i = 0; i < 256; ++i)
            YUVTables[3][i] = (i - 128) * 52291 / 32768;
        for (i = 0; i < 256; ++i)
            YUVTables[0][i] = (i - 128) * 66120 / 32768;
        yuv_tables_ready = 1;
    }
}
