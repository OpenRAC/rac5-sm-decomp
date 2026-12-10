/* USA BOOT 0x01EACB10, 1544 reviewed body bytes.
 * Initialises the YUV-to-RGB conversion tables: per-channel shift setup for the
 * packed output format, luma and clamp tables, and the four chroma tables.
 * EXACT with the pinned GNU EE compiler at -O2 -G0 (as gnu-ee-trial, no extra
 * flags). The shared value 3 of format 8/9 and the clamp-table luma index both
 * go through the function-wide variable `cap`, which makes them a global
 * allocation like retail's. The format 8/9 shifts are written through a local
 * pointer to the first channel slot, with the red left zero store placed
 * between the red right and green right stores, so that the green right store
 * is the one left for the branch delay slot. The lookup-table pointers are read
 * through one-member structs aliased to the real symbols so that the loops
 * re-read them after each store, as retail does. */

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
