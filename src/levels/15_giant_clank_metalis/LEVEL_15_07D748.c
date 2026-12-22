/* RAC5 role
 * Symbol: func_07D748
 * Name: SetupBlendedDrawState
 * Kind: inferred
 * Subsystem: Graphics / Display list
 * Confidence: medium
 * Behavior: Queues two graphics register values (0x48 for register 0x42 and
 *   5 for register 8) in the current display list, then appends a two-quadword
 *   packet whose second quadword is copied from a constant record. Afterwards
 *   it sets the depth test, alpha test and depth write modes and passes a
 *   matrix for slot 2. It returns nothing.
 * Evidence: db_dlist and g_cntTag are the named display list objects, and
 *   func_082A08, func_0828E8 and func_082D60 are the bodies named
 *   SYSTEM_SetDepthTestMode, SYSTEM_SetAlphaTestMode and SYSTEM_SetDepthWrite.
 *   func_081530 forwards slot 2 and D_0016C540 to the matrix upload. The
 *   meaning of the record at D_00165168 is not established. The caller passes
 *   a flag and a layer number that this function does not read.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07D748; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x07D748 */
typedef unsigned int QW __attribute__((mode(TI)));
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

extern struct DbDlist db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern DLIB_GIFTAG D_00165168;
extern char D_0016C540[];

extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(struct Ctx *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(struct Ctx *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(struct Ctx *);
extern void func_082A08(int a, int b);
extern void func_0828E8(int a, int b, int c);
extern void func_082D60(int a);
extern void func_081530(int a, void *p);

void func_07D748(int unusedFlag, int unusedLayer)
{
    struct Ctx *c;
    DLIB_GIFTAG tag;

    c = db_dlist.p_54;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(c);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(c, 0x48, 0x42);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(c, 5, 8);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(c);
    tag = D_00165168;
    *c->p_08 = g_cntTag;
    *(QW *)c->p_04 = 0;
    c->p_04[3] = 0x6C010015;
    *(QW *)(c->p_04 + 4) = *(QW *)&tag;
    *(unsigned short *)c->p_08 = 2;
    c->p_04 = c->p_04 + 8;
    c->p_08 = (DLIB_GIFTAG *)c->p_04;
    c->p_04 = c->p_04 + 4;
    func_082A08(1, 2);
    func_0828E8(1, 0, 6);
    func_082D60(0);
    func_081530(2, D_0016C540);
}
