/* USA LEVEL_15.REL:0x083818.
 * pinned/gnu-ee-trial, 896/896 linked bytes, 201 differing words, first at +0x0.
 * Texture-upload and register-packet form adapted from the boot
 * reconstruction. Recover the original cleared stack object's ownership
 * and the division route before revisiting packet and import scheduling.
 */
/* Placement adaptation of the retained boot TEXMGR_SetCurrent C. */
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

extern tDbDlist db_dlist;
typedef struct { unsigned int words[4]; } DLIB_GIFTAG;
extern DLIB_GIFTAG g_cntTag;
extern tGIM_SLOT D_001B7048[];
extern unsigned char D_0014B51C;
extern unsigned int g_TEXMGR_LastTex;
extern unsigned int g_TextureMemory;
extern unsigned int g_PaletteMemory;
extern float logf(float);
extern int func_0848D0(float);
extern ImageInfo *func_081118(tGIM_SLOT *);
extern int get_psm_from_pixel_mode__Fi(int);
extern void func_084648(DLIB_DISPLIST *, tGIM_SLOT *, int, int);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *, QWdata *, int);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

static inline void set_tex_regs(QWdata *q, long tbp, int cbp, long k, long psm, int width, int height) {
    QWdata *regs = q;
    int tbw;
    int tw;
    int th;
    GsTex1 *tex1;

    tbw = width / 64;
    regs[1].addr = 0x14;
    regs[2].addr = 6;
    regs[3].addr = 0x34;
    regs[4].addr = 0x36;
    regs[0].addr = 0x3F;
    if (tbw < 1) {
        tbw = 1;
    }
    for (th = 0; (1 << th) < height; th++) {
    }
    for (tw = 0; (1 << tw) < width; tw++) {
    }
    q[2].data = ((((((((long)cbp | 0x2000000) << 3 | 1) << 4 | th) << 4 | tw) << 6 | psm) << 6 | tbw) << 14) | tbp;
    tex1 = (GsTex1 *)&q[1].data;
    tex1->lcm = 0;
    tex1->mxl = 0;
    tex1->mmag = 1;
    tex1->mmin = 5;
    tex1->mtba = 0;
    tex1->l = 0;
    tex1->k = k;
}

void func_083818(unsigned int id) {
    QWdata regs[5];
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
    QWdata *q;

    if (D_0014B51C) {
        id |= 0x80000000;
    }
    if (g_TEXMGR_LastTex == id) {
        return;
    }
    dl = db_dlist.pDlist;
    tbp = g_TextureMemory;
    cbp = g_PaletteMemory;
    tex = (tGIM_SLOT *)((char *)D_001B7048 + id * (unsigned int)sizeof(*tex));
    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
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
    q = regs;
    psm = get_psm_from_pixel_mode__Fi(info->depth);
    set_tex_regs(q, tbp, cbp, k, psm, width, height);
    q[0].data = 1;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(dl);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(dl, regs, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(dl);
    g_TEXMGR_LastTex = id;
}
