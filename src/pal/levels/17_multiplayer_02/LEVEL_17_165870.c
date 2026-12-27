/* RAC5 role
 * Symbol: func_165870
 * Name: RazorbackSpikeUpdate
 * Kind: descriptive
 * Subsystem: Enemies / Razorback spike
 * Confidence: high
 * Behavior: Per-frame update of a spike: forgets its target when that is
 *   flagged as removed, then runs the handler of its flying or its stuck
 *   state. After 250 frames in the third state it raises an object flag,
 *   unlinks its collision node and emits a set number of particles at random
 *   points along its axis; in the last state it lowers its alpha by 66 a frame
 *   and removes itself when that falls below zero.
 * Evidence: The body is the update method of RazorbackSpike. The particle
 *   size range, count and color range come from the constant table D_002D6B48,
 *   func_100988 blends two colors by a random factor and func_06FF78 removes
 *   an object. The state handlers func_165BC8 and func_165E78 are separate
 *   routines.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x166C40
 */

/* LEVEL_17.REL:0x166C40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Node Node;

struct Node {
    Node *next_00;
    char pad_04[0x10];
    Node *prev_14;
};

typedef struct {
    char pad_00[0x64];
    unsigned int flags_64;
} Target;

typedef struct {
    char pad_00[0x14];
    Target *target_14;
} Setup;

typedef struct {
    char pad_00[0x10];
    Vec3 dir_10;
    char pad_1C[0x14];
    Vec3 pos_30;
    char pad_3C[9];
    unsigned char state_45;
    char pad_46[0xE];
    Setup *setup_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    unsigned int tint_68;
    char pad_6C[4];
    float timer_70;
} Obj;

typedef struct {
    float speed_00;
    char pad_04[0x10];
    float lo_14;
    float hi_18;
    char pad_1C[0x24];
    unsigned int color_40;
    unsigned int color_44;
    unsigned int count_48;
} Spray;

extern const Spray D_002D6B48;
extern char D_001C01B8[];

extern int rand(void);
extern void func_06FF78(Obj *o, int mode);
extern void func_165BC8(Obj *o);
extern void func_165E78(Obj *o);
extern int func_100988(unsigned int a, unsigned int b, float t);
extern void func_0D3560(int a0, Vec4 *pos, void *p, float f0, float f1, float f2, float f3, float f4, float f5, unsigned int color, float f6, int t0, int t1, float f7, int t2, int t3, int s0, unsigned int s1);

static __inline__ float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return Random() * span + lo;
}

static __inline__ float RandomBetween(float lo, float hi)
{
    float span = hi - lo;

    return lo + span * Random();
}

static __inline__ void MulAdd(Vec4 *d, Vec3 *a, Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Unlink(Node *n)
{
    if (n->prev_14 != 0) {
        n->prev_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->prev_14 = n->prev_14;
        }
        n->prev_14 = 0;
    }
}


static __inline__ void Sprite(Vec4 *pos, float size, float grow, unsigned int color, int life, unsigned int mask)
{
    func_0D3560(0, pos, D_001C01B8, size, grow, (9.0f / STEP), (9.0f / STEP), 0.0f, 0.0f, color, 1.0f, 3, 0x2D, 0.0f, 1, 1, life, mask);
}

static __inline__ void EmitOne(Obj *o, const Spray *s)
{
    Vec4 p;
    Vec4 *q = &p;
    float speed;

    MulAdd(q, &o->pos_30, &o->dir_10, RandomRange(-0.4f, 0.4f));
    p.w = 1.0f;
    speed = RandomBetween(s->lo_14, s->hi_18);
    Sprite(q, speed, D_002D6B48.speed_00, func_100988(s->color_40, s->color_44, Random()), 1000, 0xFFFFFFFF);
}

void func_165870(Obj *o)
{
    Setup *setup = o->setup_54;
    Node *n = o->node_58;
    int alpha;
    unsigned int i;

    if (setup->target_14 != 0 && (setup->target_14->flags_64 & 6) != 0) {
        setup->target_14 = 0;
    }
    switch (o->state_45) {
    case 0:
        func_165BC8(o);
        break;
    case 1:
        func_165E78(o);
        break;
    case 2:
        o->timer_70 += 1.0f;
        if (o->timer_70 >= 250.0f) {
            o->tint_68 = 0xFFFFFFFF;
            o->flags_64 |= 0x40;
            o->state_45 = 3;
            Unlink(n);
            for (i = 0; i < D_002D6B48.count_48; i++) {
                EmitOne(o, &D_002D6B48);
            }
        }
        break;
    case 3:
        alpha = (o->tint_68 >> 24) - 0x55;
        if (alpha < 0) {
            func_06FF78(o, 1);
        } else {
            o->tint_68 = (alpha << 24) | 0xFFFFFF;
        }
        break;
    }
}
