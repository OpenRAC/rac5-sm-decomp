/* RAC5 role
 * Symbol: func_083550
 * Name: TEXMGR_SetActiveTextureFromRenderTarget
 * Kind: descriptive
 * Subsystem: Graphics / Texture manager
 * Confidence: high
 * Behavior: Makes a render target the current texture. It starts a new
 *   packet in the display list, works out the buffer width and the
 *   power-of-two exponents from the size of the target, fills the registers
 *   for the texture flush, the filter, the texture address and the two mipmap
 *   addresses, and adds the five registers to the list. The flag selects
 *   whether the alpha of the target is used.
 * Evidence: It has the symbol of its twin in the main executable at
 *   0x01E7BFC0. It reads the address, the size and the pixel format of the
 *   target, writes the register numbers 0x3F, 0x14, 0x06, 0x34 and 0x36, and
 *   sends the registers with
 *   dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai. func_0848D0
 *   converts the level-of-detail bias to the register format.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x083550, LEVEL_21.REL + 0x083550; 21
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x083550 */
typedef unsigned long u64;

typedef struct {
    unsigned int w[4];
} Tag;

typedef struct {
    char pad_00[4];
    Tag *cur;
    Tag *begin;
} DisplayList;

typedef struct {
    char pad_00[0x54];
    DisplayList *list;
} DisplayListState;

typedef struct {
    unsigned int address;
    char pad_04[4];
    unsigned short width;
    unsigned short height;
    char pad_0C[4];
    int format;
} RenderTarget;

typedef struct {
    u64 LCM : 1;
    u64 pad_1 : 1;
    u64 MXL : 3;
    u64 MMAG : 1;
    u64 MMIN : 3;
    u64 MTBA : 1;
    u64 pad_10 : 9;
    u64 L : 2;
    u64 pad_21 : 11;
    u64 K : 12;
    u64 pad_44 : 20;
} Tex1;

typedef struct {
    u64 TBP0 : 14;
    u64 TBW : 6;
    u64 PSM : 6;
    u64 TW : 4;
    u64 TH : 4;
    u64 TCC : 1;
    u64 TFX : 2;
    u64 CBP : 14;
    u64 CPSM : 4;
    u64 CSM : 1;
    u64 CSA : 5;
    u64 CLD : 3;
} Tex0;

typedef struct {
    union {
        u64 value;
        Tex1 tex1;
        Tex0 tex0;
    } data;
    u64 address;
} GsRegister;

extern DisplayListState db_dlist;
extern Tag g_cntTag;

extern void *memset(void *dst, int value, unsigned int size);
extern float logf(float x);
extern int func_0848D0(float value);
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DisplayList *list);
extern void dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(DisplayList *list, void *data, int count);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DisplayList *list);

static __inline__ void SetTex1(GsRegister *reg, int k, int max_level)
{
    Tex1 *tex1 = &reg->data.tex1;

    tex1->LCM = 0;
    tex1->MXL = max_level;
    tex1->MMAG = 1;
    tex1->MMIN = 5;
    tex1->MTBA = 0;
    tex1->L = 0;
    tex1->K = k;
}

/* Buffer address and width of the smaller levels of a texture. */
typedef struct {
    int address[3];
    int width[3];
} TextureLevels;

/*
 * Fills the five registers that select a texture: TEXFLUSH, TEX1, TEX0 and the two mipmap address registers.
 * max_level is the highest mipmap level; a render target has only level 0.
 */
static __inline__ void SetTextureRegisters(GsRegister *regs, int address, int palette, int format, int width, int height, int k, int max_level)
{
    TextureLevels levels;
    int columns;
    int tbw;
    int height_bits;
    int width_bits;
    int i;

    memset(&levels, 0, sizeof(levels));
    columns = width / 64;
    for (i = 0; i < max_level; i++) {
        levels.address[i] = address;
        levels.width[i] = columns;
    }
    tbw = columns;
    if (tbw < 1)
        tbw = 1;
    regs[2].address = 0x06;
    regs[1].address = 0x14;
    regs[3].address = 0x34;
    regs[4].address = 0x36;
    regs[0].address = 0x3F;
    height_bits = 0;
    while ((1 << height_bits) < height)
        height_bits++;
    i = 0;
    while ((1 << i) < width)
        i++;
    width_bits = i;
    regs[2].data.value = ((((((((long)palette | 0x2000000) << 3 | 1) << 4 | height_bits) << 4 | width_bits) << 6 | format) << 6 | tbw) << 14) | address;
    SetTex1(&regs[1], k, max_level);
    regs[0].data.value = 1;
}

static __inline__ void EndTag(DisplayList *list)
{
    Tag *tag;

    *list->begin = g_cntTag;
    tag = list->cur;
    tag->w[3] = 0x13000000;
    tag->w[1] = 0;
    tag->w[2] = 0;
    tag->w[0] = 0;
    list->cur++;
    *(unsigned short *)list->begin = 1;
    list->begin = list->cur;
    list->cur++;
}

void func_083550(RenderTarget *target, int use_alpha)
{
    GsRegister regs[5];
    DisplayList *list = db_dlist.list;
    int address = target->address >> 8;
    int lod_bias;
    int width;
    int height;
    int format;

    EndTag(list);
    lod_bias = func_0848D0(-(logf(10000.0f) / 0.6931471824645996f));
    width = target->width;
    height = target->height;
    format = target->format;
    SetTextureRegisters(regs, address, 0, format, width, height, lod_bias, 0);
    regs[2].data.tex0.TCC = (unsigned char)use_alpha;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_block__FP13DLIB_DISPLISTP6QWdatai(list, regs, 5);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
}
