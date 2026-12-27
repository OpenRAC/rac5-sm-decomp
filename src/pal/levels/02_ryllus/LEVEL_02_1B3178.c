/* RAC5 role
 * Symbol: func_1B3178
 * Name: ResolveTimedLink
 * Kind: descriptive
 * Subsystem: Level data / Record setup
 * Confidence: high
 * Behavior: Returns zero for a missing link. Otherwise resolves the level offset,
 *   scales the adjacent value by 1/25 and returns one.
 * Evidence: The level base is added before the multiply. The linked object type is
 *   unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1B4648
 */
typedef struct {
    int w0;
    float f4;
} Rec;

typedef struct {
    char pad0[0x54];
    Rec *rec;
} Obj;

extern int D_0021BD54;

static __inline__ int Fixup(int *slot)
{
    int value = *slot;

    if (value == 0)
        return 0;
    *slot = D_0021BD54 + value;
    return 1;
}

int func_1B3178(Obj *o)
{
    Rec *r = o->rec;

    if (!Fixup(&r->w0))
        return 0;
    r->f4 = r->f4 * (1.0f / 25.0f);
    return 1;
}
