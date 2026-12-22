/* RAC5 role
 * Symbol: func_030090
 * Name: ResolvePathLinks
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Turns the stored offsets of a path record into addresses. Clears
 *   the third link when it is not valid. Returns 0 when the shape set in the
 *   second link has another count than 2 at 0x14; otherwise sets the mode byte
 *   at 0x29 to 0 and the byte at 0x28 to 2 and returns 1. The second argument
 *   is not read.
 * Evidence: The offsets are relative to D_0021BD54 and a link counts as
 *   valid when its word at 0x40 is not zero. The path step reads the same mode
 *   byte. The activation functions that call it pass their object as the
 *   second argument.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x030090; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x030090 */
typedef struct Obj030090 {
    unsigned char pad_00[0x10];
    int f_10;
    int f_14;
    int f_18;
    unsigned char pad_1C[0xC];
    unsigned char b_28;
    unsigned char b_29;
} Obj030090;

extern int D_0021BD54;

static __inline__ int Rebase(int *p)
{
    if (*p == 0)
        return 0;
    *p = D_0021BD54 + *p;
    return 1;
}

int func_030090(Obj030090 *o, void *object) {
    int p;

    if (o->f_10 != 0) {
        o->f_10 = D_0021BD54 + o->f_10;
    }
    if (o->f_18 != 0) {
        p = D_0021BD54 + o->f_18;
        if (*(int *)(p + 0x40) == 0) {
            o->f_18 = 0;
        } else {
            o->f_18 = p;
        }
    }
    if (Rebase(&o->f_14) && *(unsigned short *)((unsigned char *)o->f_14 + 0x14) != 2)
        return 0;
    o->b_29 = 0;
    o->b_28 = 2;
    return 1;
}
