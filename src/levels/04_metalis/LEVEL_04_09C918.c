/* RAC5 role
 * Symbol: func_09C918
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
 *   func_0A7320, func_0A7200 and func_0A7678 are the bodies named
 *   SYSTEM_SetDepthTestMode, SYSTEM_SetAlphaTestMode and SYSTEM_SetDepthWrite.
 *   func_0A5DE0 forwards slot 2 and D_00231740 to the matrix upload. The
 *   meaning of the record at D_0022A368 is not established. The caller passes
 *   a flag and a layer number that this function does not read.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x09C918; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x09C918 */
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
extern DLIB_GIFTAG D_0022A368;
extern char D_00231740[];

extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(struct Ctx *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(struct Ctx *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(struct Ctx *);
extern void func_0A7320(int a, int b);
extern void func_0A7200(int a, int b, int c);
extern void func_0A7678(int a);
extern void func_0A5DE0(int a, void *p);

void func_09C918(int unusedFlag, int unusedLayer)
{
    struct Ctx *c;
    DLIB_GIFTAG tag;

    c = db_dlist.p_54;
    dlib_displist_direct_begin__FP13DLIB_DISPLIST(c);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(c, 0x48, 0x42);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(c, 5, 8);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(c);
    tag = D_0022A368;
    *c->p_08 = g_cntTag;
    *(QW *)c->p_04 = 0;
    c->p_04[3] = 0x6C010015;
    *(QW *)(c->p_04 + 4) = *(QW *)&tag;
    *(unsigned short *)c->p_08 = 2;
    c->p_04 = c->p_04 + 8;
    c->p_08 = (DLIB_GIFTAG *)c->p_04;
    c->p_04 = c->p_04 + 4;
    func_0A7320(1, 2);
    func_0A7200(1, 0, 6);
    func_0A7678(0);
    func_0A5DE0(2, D_00231740);
}
