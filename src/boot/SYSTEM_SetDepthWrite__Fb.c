/* RAC5 role
 * Symbol: SYSTEM_SetDepthWrite__Fb
 * Name: SYSTEM_SetDepthWrite
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: Records the depth write flag and queues the depth buffer register
 *   in the display list, with its write mask set when the flag is clear.
 * Evidence: The boot symbol table names this address. The flag goes to
 *   D_01F78BD9 and its inverted low bit to bit 32 of the value for register
 *   0x4E, the graphics chip's depth buffer register.
 * Scope: SCUS_976.15, BOOT 0x01E85820, one placement
 */

/* USA boot 0x01E85820, 240 bytes. Same body as the accepted level copies of
 * this function.
 */
struct Pk16 {
    char b[16];
};

struct Ctx {
    int pad_00;
    unsigned int *p_04;
    struct Pk16 *p_08;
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
extern struct Pk16 g_cntTag;
extern struct Target *g_pCurrentRenderTarget;
extern unsigned char D_01F78BD9;
typedef struct { char pad0[4]; unsigned long *cur; } DLIB_DISPLIST;
extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(int *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(int *);

void SYSTEM_SetDepthWrite__Fb(int flag)
{
    struct Ctx *c;
    struct Pk16 *src;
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
    c->p_08 = (struct Pk16 *)c->p_04;
    c->p_04 = (unsigned int *)((char *)c->p_04 + 0x10);
    dlib_displist_direct_begin__FP13DLIB_DISPLIST((int *)c);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl((DLIB_DISPLIST *)c, (unsigned long)((g_pCurrentRenderTarget->f4 >> 13) | 0x1000000) | ((unsigned long)(unsigned char)(flag ^ 1) << 32), 0x4E);
    dlib_displist_direct_end__FP13DLIB_DISPLIST((int *)c);
}
