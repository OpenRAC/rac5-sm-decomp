/*
 * Updates the collision event table, plays positional sound and emits an effect.
 *
 * The qualified division-padding route emits 552 bytes.
 * Strict links differ by 23 and 33 words starting at +0x10 in LEVEL_04
 * and LEVEL_08 respectively. Reviewed local bindings leave 23 words in each.
 *
 * Qualify the paired effect and preset bindings before comparing the signed
 * displacement and float live ranges from the first mismatch.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int ids[8];
    unsigned char values[8];
    unsigned char count;
} Table;

typedef struct {
    void *items[8];
    unsigned char kinds[8];
    unsigned char count;
} List;

typedef struct {
    char pad_00[0x14];
    float v14;
    float v18;
    float v1C;
    float v20;
} Fx;

struct Actor;
typedef struct Voice Voice;

typedef struct {
    char pad_00[0x20];
    void (*react)(float f, struct Actor *self, int a, int b, int c, int d, struct Actor *src);
} VTable;

typedef struct {
    char pad_00[0x5C];
    union {
        Table table;
        List list;
    } events_5C;
    char pad_88[2];
    unsigned char b8A;
} State;

typedef struct Actor {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    VTable *vt;
    char pad_44[0x14];
    State *state;
} Actor;

extern int D_003B3E78;
extern int D_003B3E7C;
extern int func_1F4B90(Table *table, int id, int value);
extern void func_1F4BE0(List *list, void *item, int kind);
extern float func_1D7428(char *obj);
extern void func_083E30(Actor *actor, int sound, Voice **out, int loop, int flags,
                        int relative, unsigned char priority, int spatial,
                        float a, float b, float c, float d);
extern void func_1E4A18(float f, Actor *a, Vec3 *p);
extern float sqrtf(float x);

static __inline__ void Dir(Vec3 *out, Vec3 *from, Vec3 *to)
{
    float d2;
    float inv;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    d2 = out->x * out->x + out->z * out->z;
    if (!(d2 < 2.3841858e-7f)) {
        inv = 1.0f / sqrtf(d2);
        out->z = inv * out->z;
        out->x = inv * out->x;
    }
}

static __inline__ void Fin(Vec3 *out, Vec3 *from, float k)
{
    out->x = out->x * k + from->x;
    out->y = from->y + 0.6f;
    out->z = out->z * k + from->z;
}

static __inline__ void Spawn(Actor *a, int sound)
{
    const Fx *rec = (const Fx *)sound;

    if (sound != 0)
        func_083E30(a, sound, 0, 0, 0, 0, 0, 1, rec->v14, rec->v18, rec->v1C, rec->v20);
}

int func_1E47F0(float fa, float fb, Actor *a, Actor *b)
{
    State *s;
    Vec3 out;

    s = a->state;
    if (func_1F4B90(&s->events_5C.table, (int)b, 0x16) != 0)
        return 0;
    func_1F4BE0(&s->events_5C.list, b, 0x16);
    if (s->b8A != 0)
        Spawn(a, D_003B3E7C);
    else
        Spawn(a, D_003B3E78);
    b->vt->react(fb, b, 2, 1, 0, 0, a);
    Dir(&out, &a->pos, &b->pos);
    Fin(&out, &a->pos, func_1D7428((char *)a));
    func_1E4A18(fa, a, &out);
    return 1;
}
