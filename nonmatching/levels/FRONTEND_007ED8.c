/* RAC5 role
 * Symbol: func_007ED8
 * Name: TEXMGR_SetCurrent
 * Kind: recovered
 * Subsystem: Graphics / Textures
 * Confidence: high
 * Behavior: Makes a texture current. It returns when the texture is current
 *   already. Otherwise it starts a chain packet, uploads the image and the
 *   palette, rounds a large width and height up for the pixel format, and
 *   sends the five GS registers of the texture through the display list.
 * Evidence: The boot function TEXMGR_SetCurrent__FUi has the same body and
 *   names the last texture, the two memory bases and the display list.
 *   func_008B58 uploads the image, func_005C68 gives its record.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x007ED8; 21 USA placements
 */

/* USA FRONTEND.REL:0x007ED8, 896 bytes, 21 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 896 bytes; 2 differing words by position, 4 after alignment; first difference
 * +0x200. No matching credit.
 * Remaining difference: one exchanged pair: the sign extension of the pixel mode and the
 * compare of the height. Retail has the pixel mode set in an earlier block than the
 * register addresses; a branch on a constant level count there makes the body exact, but
 * retail has no instruction of it (blocker 19).
 * Reopen with evidence of the original statement in the retail code, or when the rule of
 * blocker 19 changes.
 */
/* FRONTEND:0x007ED8 -- makes a texture current: uploads its image and sends the matching GS texture registers. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct {
    char data[100];
} TextureSlot;

typedef struct {
    char pad_00[4];
    u16 format;
    u16 mode;
    u16 width;
    u16 height;
    u16 depth;
} ImageInfo;

typedef struct {
    u32 word[4];
} DLIB_GIFTAG;

typedef struct {
    char pad_00[4];
    u32 *cur;
    u32 *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad_00[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

typedef struct {
    u64 data;
    u64 address;
} QWdata;

typedef struct {
    u64 lcm : 1;
    u64 pad_01 : 1;
    u64 mxl : 3;
    u64 mmag : 1;
    u64 mmin : 3;
    u64 mtba : 1;
    u64 pad_0A : 9;
    u64 l : 2;
    u64 pad_15 : 11;
    u64 k : 12;
    u64 pad_2C : 20;
} GsTex1;

typedef struct {
    u64 value[3];
} TextureRegion;

extern tDbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern u32 g_TEXMGR_LastTex;
extern u32 g_TextureMemory;
extern u32 g_PaletteMemory;
extern unsigned char D_0002B15C;
extern TextureSlot D_0010EC88[];

extern void *memset(void *d, int c, unsigned int n);
extern float logf(float x);
extern void func_008B58(DLIB_DISPLIST *list, TextureSlot *image, int source_base, int palette_base);
extern int func_008DE0(float f);
extern ImageInfo *func_005C68(TextureSlot *image);
extern int get_psm_from_pixel_mode__Fi(int mode);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *list);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *list, QWdata *data, int count);

/* Raises a value to a lower limit. */
static __inline__ void AtLeast(int *value, int low)
{
    *value = *value < low ? low : *value;
}

static __inline__ void SetTex1(QWdata *reg, long k)
{
    GsTex1 *tex1;

    tex1 = (GsTex1 *)&reg->data;
    tex1->lcm = 0;
    tex1->mxl = 0;
    tex1->mmag = 1;
    tex1->mmin = 5;
    tex1->mtba = 0;
    tex1->l = 0;
    tex1->k = k;
}

static __inline__ void SetTextureRegisters(QWdata *regs, int tbw, int width, int height, long psm, int tbp, int cbp, int k)
{
    int tw;
    int th;

    th = 0;
    while ((1 << th) < height)
        th++;
    tw = 0;
    while ((1 << tw) < width)
        tw++;
    regs[2].data = ((((((((long)cbp | 0x2000000) << 3 | 1) << 4 | th) << 4 | tw) << 6 | psm) << 6 | tbw) << 14) | tbp;
    SetTex1(&regs[1], k);
    regs[0].data = 1;
}

void func_007ED8(u32 texture)
{
    QWdata regs[5];
    TextureRegion region;
    DLIB_DISPLIST *list;
    TextureSlot *slot;
    ImageInfo *info;
    int source_base;
    int palette_base;
    u32 *tag;
    u32 width;
    u32 height;
    int k;
    int psm;
    int tbw;
    QWdata *data;

    if (D_0002B15C)
        texture |= 0x80000000;
    if (g_TEXMGR_LastTex == texture)
        return;
    list = db_dlist.pDlist;
    source_base = g_TextureMemory;
    palette_base = g_PaletteMemory;
    slot = &D_0010EC88[texture];
    *(DLIB_GIFTAG *)list->begin = g_cntTag;
    tag = list->cur;
    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0x13000000;
    list->cur += 4;
    *(u16 *)list->begin = 1;
    list->begin = list->cur;
    list->cur += 4;
    func_008B58(list, slot, source_base, palette_base);
    k = func_008DE0(-(logf(10000.0f) / 0.6931472f));
    info = func_005C68(slot);
    width = info->width;
    height = info->height;
    if (width > 32 && height > 32) {
        int mask;

        mask = 256 / info->depth - 1;
        height--;
        height |= height >> 1;
        height |= height >> 2;
        height |= height >> 4;
        height |= height >> 8;
        height |= height >> 16;
        height++;
        width = (width + mask) & ~mask;
    }
    psm = get_psm_from_pixel_mode__Fi(info->depth);
    data = regs;
    do {
        memset(&region, 0, sizeof(region));
        tbw = (int)width / 64;
    } while (0);
    AtLeast(&tbw, 1);
    data[2].address = 6;
    data[1].address = 0x14;
    data[3].address = 0x34;
    data[4].address = 0x36;
    data[0].address = 0x3F;
    SetTextureRegisters(data, tbw, width, height, psm, source_base, palette_base, k);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, regs, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    g_TEXMGR_LastTex = texture;
}
