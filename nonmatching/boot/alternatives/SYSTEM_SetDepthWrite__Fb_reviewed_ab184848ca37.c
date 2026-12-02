/* USA SCUS_976.15 boot: SYSTEM_SetDepthWrite__Fb, 0x01E85820..0x01E85910.
 * Adapted from this repository's accepted FRONTEND source. The 240-byte body
 * matched on the default GNU and gnu-ee-trial routes with -O2 -G0 on
 * 14 November 2026. SDK991111 produced 224 bytes and first differed at byte 0.
 * On 2 December the four-word DLIB_GIFTAG view used by the display-list
 * routines reproduced all 240 bytes on the pinned default route.
 *
 * The flag follows the existing C convention for the mangled boolean input.
 * Its low byte is saved at db_dlist + 0x69. The original low-byte XOR contributes
 * the upper half of the 64-bit render word. The body adds the tag and header
 * through db_dlist + 0x54 and calls the three named display-list helpers.
 * The accepted REL implementations use the same rendering operation.
 */
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

struct Ctx {
    int pad_00;
    unsigned int *p_04;
    DLIB_GIFTAG *p_08;
};

struct DbDlist {
    char pad_00[0x54];
    struct Ctx *p_54;
};

struct Target {
    int f0;
    unsigned int f4;
};

extern struct DbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern struct Target *g_pCurrentRenderTarget;
extern unsigned char D_01F78BD9;
typedef struct { char pad0[4]; unsigned long *cur; } DLIB_DISPLIST;
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(int *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(int *);

void SYSTEM_SetDepthWrite__Fb(int flag)
{
    struct Ctx *c;
    DLIB_GIFTAG *src;
    unsigned int *w;
    unsigned int hdr;
    unsigned short one;

    c = db_dlist.p_54;
    D_01F78BD9 = flag;
    src = &g_cntTag;
    hdr = 0x13000000;
    one = 1;
    *c->p_08 = *src;
    w = c->p_04;
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = hdr;
    c->p_04 = (unsigned int *)((char *)c->p_04 + 0x10);
    *(unsigned short *)c->p_08 = one;
    c->p_08 = (DLIB_GIFTAG *)c->p_04;
    c->p_04 = (unsigned int *)((char *)c->p_04 + 0x10);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST((int *)c);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl((DLIB_DISPLIST *)c, (unsigned long)((g_pCurrentRenderTarget->f4 >> 13) | 0x1000000) | ((unsigned long)(unsigned char)(flag ^ 1) << 32), 0x4E);
    dlib_displist_direct_end__FP13DLIB_DISPLIST((int *)c);
}
