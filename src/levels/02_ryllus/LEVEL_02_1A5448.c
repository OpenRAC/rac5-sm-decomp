/* RAC5 role
 * Symbol: func_1A5448
 * Name: RetireAttachedEffect
 * Kind: inferred
 * Subsystem: Effects / Attached segments
 * Confidence: medium
 * Behavior: Releases the owner's key when the owner has one, stops the
 *   running segment through its bank and marks the handle as unused, and
 *   clears the object's mode byte. It then builds a direction half a unit long
 *   from the given point to the object, adds half of D_0023B670 to it (or uses
 *   D_0023B670 alone when both points coincide), and starts a replacement
 *   effect with that direction. Finally it sets the record's state to 3.
 * Evidence: func_09BF28 receives the bank chosen by the slot byte and the
 *   16-bit handle that is reset to 0xFFFF, and func_028E70 adds the key to a
 *   small fixed set. func_1E48B8 gets the direction, a constant table and -1
 *   and draws random values; the visible effect is not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A5448; one complete USA placement
 */

/* LEVEL_02.REL:0x1A5448 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short id;
    unsigned char pad2;
    unsigned char slot;
    char pad4[4];
    char out[0x20];
    unsigned char state;
} State;

typedef struct {
    char pad00[0x0C];
    unsigned char has_key;
} Owner;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x45 - 0x3C];
    unsigned char mode;
    char pad46[0x54 - 0x46];
    Owner *owner;
    State *state;
    int key;
} Obj;

typedef struct {
    char pad[0x68];
} Bank;

extern Bank D_00246BF8[];
extern Vec3 D_0023B670;
extern char D_0023B658[];

extern void func_028E70(int key);
extern void func_09BF28(Bank *bank, unsigned int id);
extern void func_1E48B8(Obj *o, void *out, char *table, Vec3 *dir, int n);
extern float sqrtf(float x);

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float SetLength(Vec3 *v, float len)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;
    float old;
    float k;

    if (sq < 2.384185791015625e-07f)
        return 0.0f;
    old = sqrtf(sq);
    k = len / old;
    v->x *= k;
    v->y *= k;
    v->z *= k;
    return old;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *s, float k)
{
    d->x = d->x + s->x * k;
    d->y = d->y + s->y * k;
    d->z = d->z + s->z * k;
}

static __inline__ void Release(Bank *bank, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_09BF28(bank, *id);
        *id = 0xFFFF;
    }
}

void func_1A5448(Obj *self, Vec3 *from)
{
    State *st;
    Vec3 dir;

    st = self->state;
    if (self->owner->has_key != 0)
        func_028E70(self->key);
    Release(&D_00246BF8[st->slot], &st->id);
    self->mode = 0;
    Subtract(&dir, &self->pos, from);
    if (SetLength(&dir, 0.5f) == 0.0f)
        Copy(&dir, &D_0023B670);
    else
        AddScaled(&dir, &D_0023B670, 0.5f);
    func_1E48B8(self, st->out, D_0023B658, &dir, -1);
    st->state = 3;
}
