/* RAC5 role
 * Symbol: func_1D8668
 * Name: ResetObjectCounters
 * Kind: inferred
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Sets the object timer to 100 and clears five consecutive words in the
 *   linked record. Returns one.
 * Evidence: The reset covers the first five slots and writes the first slot last. The
 *   individual counter meanings are uncertain.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1D9AF8
 */
typedef struct {
    char pad0[0xC];
    int w[5];
} Sub;

typedef struct {
    char pad0[0x58];
    Sub *sub;
    char pad5C[0x14];
    float f70;
} Obj;

int func_1D8668(Obj *o)
{
    Sub *s = o->sub;

    o->f70 = 100.0f;
    s->w[1] = 0;
    s->w[2] = 0;
    s->w[3] = 0;
    s->w[4] = 0;
    s->w[0] = 0;
    return 1;
}
