/* RAC5 role
 * Symbol: TEXMGR_SetActiveTextureFromRenderTarget__FP12RenderTargetb
 * Name: TEXMGR_SetActiveTextureFromRenderTarget
 * Kind: recovered
 * Subsystem: Graphics / Textures
 * Confidence: high
 * Behavior: Makes a render target the current texture. Starts a new packet
 *   in the current display list, works out the power-of-two exponents and
 *   buffer width from the target's size, and adds the texture flush, texture
 *   filter, texture address and mipmap address registers. The flag selects
 *   whether the target's alpha is used.
 * Evidence: The boot symbol table names this address. It reads the address,
 *   size and pixel format of the render target, writes GS register numbers
 *   0x3F, 0x14, 0x06, 0x34 and 0x36, and sends the five registers with
 *   dlib_displist_add_data_block.
 * Scope: SCUS_976.15, BOOT 0x01E7BFC0, one placement
 */

/* USA boot 0x01E7BFC0, 712 bytes. */
typedef struct RenderTarget {
    unsigned int address;
    unsigned int field04;
    unsigned short width;
    unsigned short height;
    unsigned int field0c;
    int psm;
} RenderTarget;

typedef struct {
    int pad0;
    unsigned int *cur;
    unsigned int *tag;
} DLIB_DISPLIST;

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
    unsigned long tbp0 : 14;
    unsigned long tbw : 6;
    unsigned long psm : 6;
    unsigned long tw : 4;
    unsigned long th : 4;
    unsigned long tcc : 1;
    unsigned long tfx : 2;
    unsigned long cbp : 14;
    unsigned long cpsm : 4;
    unsigned long csm : 1;
    unsigned long csa : 5;
    unsigned long cld : 3;
} GsTex0;

extern DLIB_DISPLIST *display_list_current;
extern char g_cntTag[];
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern float logf(float);
extern int float_to_k__Ff(float);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DLIB_DISPLIST *, QWdata *, int);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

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

/* Buffer address and width of the three smaller levels that MIPTBP1 describes. */
typedef struct {
    int address[3];
    int width[3];
} TextureLevels;

/*
 * Fills the five GS registers that select a texture: TEXFLUSH, TEX1, TEX0, MIPTBP1 and MIPTBP2.
 * max_level is the highest mipmap level; a render target has only level 0.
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

/* Makes a render target the current texture; tcc selects whether its alpha is used. */
void TEXMGR_SetActiveTextureFromRenderTarget__FP12RenderTargetb(RenderTarget *target, int tcc)
{
    QWdata regs[5];
    DLIB_DISPLIST *list = display_list_current;
    int tbp = target->address >> 8;
    int k;

    NewPacket(list);
    k = float_to_k__Ff(-(logf(10000.0f) / 0.6931472f));
    SetTextureRegs(regs, tbp, 0, k, target->psm, target->width, target->height, 0);
    ((GsTex0 *)&regs[2].data)->tcc = (unsigned char)tcc;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, regs, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
}
