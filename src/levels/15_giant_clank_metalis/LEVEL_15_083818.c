/* RAC5 role
 * Symbol: func_083818
 * Name: TEXMGR_SetCurrent
 * Kind: descriptive
 * Subsystem: Graphics / Texture manager
 * Confidence: high
 * Behavior: Makes a texture the current one unless it already is; with the
 *   double-texture flag set the top bit of the index is set first. It uploads
 *   the pixels and the palette through the display list, rounds the size of
 *   images above 32 by 32 up, and sends five texture register values: flush,
 *   TEX1, TEX0 and the two mipmap registers. Then it remembers the index in
 *   g_TEXMGR_LastTex.
 * Evidence: It has the symbol of its twin in the main executable at
 *   0x01E7C288. func_084648 transfers the image, the register numbers 0x3F,
 *   0x14, 6, 0x34 and 0x36 are the GS addresses, and g_TEXMGR_LastTex holds
 *   the last index. The two mipmap registers get no value, because only level
 *   0 exists; what the loop over smaller levels stores is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x083818, LEVEL_21.REL + 0x083818; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x083818 */
/* FRONTEND.REL:0x007ED8 -- makes a texture the current one: upload, then five texture registers. */
typedef struct { char b[100]; } tGIM_SLOT;

typedef struct {
    char pad_00[4];
    unsigned short format;
    unsigned short mode;
    unsigned short width;
    unsigned short height;
    unsigned short depth;
} ImageInfo;

typedef struct {
    char pad0[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

typedef struct {
    unsigned long data;
    unsigned long addr;
} QWdata;

typedef struct {
    unsigned long lcm : 1;
    unsigned long pad01 : 1;
    unsigned long mxl : 3;
    unsigned long mmag : 1;
    unsigned long mmin : 3;
    unsigned long mtba : 1;
    unsigned long pad0A : 9;
    unsigned long l : 2;
    unsigned long pad15 : 11;
    unsigned long k : 12;
    unsigned long pad2C : 20;
} GsTex1;

typedef struct {
    unsigned long registers[3];
} GsTextureState;

extern tDbDlist db_dlist;
extern char g_cntTag[];
extern tGIM_SLOT D_001B7048[];
extern unsigned char D_0014B51C;
extern unsigned int g_TEXMGR_LastTex;
extern unsigned int g_TextureMemory;
extern unsigned int g_PaletteMemory;
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern float logf(float);
extern int func_0848D0(float);
extern ImageInfo *func_081118(tGIM_SLOT *);
extern int get_psm_from_pixel_mode__Fi(int);
extern void func_084648(DLIB_DISPLIST *, tGIM_SLOT *, int, int);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *, QWdata *, int);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

/* Buffer address and width of the three smaller levels that MIPTBP1 describes. */
typedef struct {
    int address[3];
    int width[3];
} TextureLevels;

/*
 * Fills the five GS registers that select a texture: TEXFLUSH, TEX1, TEX0, MIPTBP1 and MIPTBP2.
 * max_level is the highest mipmap level; these textures have only level 0.
 */
static inline void SetTextureRegs(QWdata *regs, int tbp, int cbp, int k, int psm, int width, int height, int max_level)
{
    TextureLevels levels = { { 0 } };
    int columns = width / 64;
    int tbw;
    int th;
    int tw;
    int i;
    GsTex1 *tex1;

    for (i = 0; i < max_level; i++) {
        levels.address[i] = tbp;
        levels.width[i] = columns;
    }
    tbw = columns;
    if (tbw < 1)
        tbw = 1;
    regs[2].addr = 6;
    regs[1].addr = 0x14;
    regs[3].addr = 0x34;
    regs[4].addr = 0x36;
    regs[0].addr = 0x3F;
    for (th = 0; (1 << th) < height; th++)
        ;
    for (i = 0; (1 << i) < width; i++)
        ;
    tw = i;
    regs[2].data = ((((((((long)cbp | 0x2000000) << 3 | 1) << 4 | th) << 4 | tw) << 6 | psm) << 6 | tbw) << 14) | tbp;
    tex1 = (GsTex1 *)&regs[1].data;
    tex1->lcm = 0;
    tex1->mxl = max_level;
    tex1->mmag = 1;
    tex1->mmin = 5;
    tex1->mtba = 0;
    tex1->l = 0;
    tex1->k = k;
    regs[0].data = 1;
}

void func_083818(unsigned int id) {
    QWdata regs[5];
    QWdata *q;
    DLIB_DISPLIST *dl;
    tGIM_SLOT *tex;
    ImageInfo *info;
    int tbp;
    int cbp;
    unsigned int *p;
    int k;
    unsigned int width;
    unsigned int height;
    int psm;

    if (D_0014B51C) {
        id |= 0x80000000;
    }
    if (g_TEXMGR_LastTex == id) {
        return;
    }
    dl = db_dlist.pDlist;
    tbp = g_TextureMemory;
    cbp = g_PaletteMemory;
    tex = &D_001B7048[id];
    memcpy(dl->begin, g_cntTag, 16);
    p = dl->cur;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x13000000;
    dl->cur += 4;
    *(unsigned short *)dl->begin = 1;
    dl->begin = dl->cur;
    dl->cur += 4;
    func_084648(dl, tex, tbp, cbp);

    k = func_0848D0(-(logf(10000.0f) / 0.6931472f));
    info = func_081118(tex);
    width = info->width;
    height = info->height;
    if (width > 32 && height > 32) {
        int mask = 256 / info->depth - 1;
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
    q = regs;
    SetTextureRegs(q, tbp, cbp, k, psm, width, height, 0);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(dl);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(dl, regs, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(dl);
    g_TEXMGR_LastTex = id;
}
