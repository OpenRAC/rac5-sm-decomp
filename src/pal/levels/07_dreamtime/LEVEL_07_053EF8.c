/* RAC5 role
 * Symbol: func_053EF8
 * Name: ApplyBlockVector
 * Kind: inferred
 * Subsystem: Level logic
 * Confidence: low
 * Behavior: Copies the vector of the object's block into its second vector slot when
 *   the block has a weight, stores the weight and its step of 0.04 for 1/30 s, loads
 *   three globals and updates.
 * Evidence: The body copies four floats and ends with func_048C70. The meaning of the
 *   vector is not known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x054068
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 v;
    float weight;
} Block;

typedef struct {
    char padC0[0xC0];
    Block block;
    char padD4[0x210 - 0xD4];
    Vec4 slot;
    char pad220[0x230 - 0x220];
    float f230;
    float f234;
    float f238;
    char pad23C[4];
    float f240;
    char pad244[0x26C - 0x244];
    float f26C;
} Obj;

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

extern float D_00208AD4[1];
extern float D_00208AD8[1];
extern float D_00208ADC[1];
extern void func_048C70(Obj *o);

void func_053EF8(Obj *o)
{
    Block *b = &o->block;
    Vec4 t;
    float s;

    if (b != 0) {
        s = b->weight;
        t = b->v;
        if (s != 0.0f) {
            Copy4(&o->slot, &t);
            s = 1.0f;
        }
        o->f26C = s;
        o->f240 = s * (0.03999999910593033f * STEP);
    }
    o->f230 = D_00208AD4[0];
    o->f234 = D_00208AD8[0];
    o->f238 = D_00208ADC[0];
    func_048C70(o);
}
