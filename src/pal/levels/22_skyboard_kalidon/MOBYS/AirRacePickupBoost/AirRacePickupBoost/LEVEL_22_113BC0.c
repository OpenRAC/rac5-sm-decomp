/* RAC5 role
 * Symbol: func_113BC0
 * Name: EnterBoardState
 * Kind: inferred
 * Subsystem: Skyboard / State
 * Confidence: medium
 * Behavior: Changes the state byte of an object when the new state differs
 *   from the old one. State 1 clears a flag bit and, unless a flag byte is
 *   set, rescales two vectors of the linked data to length 5 and two to length
 *   4. State 2 adjusts the global meter, records a global value and a timer
 *   half a second ahead, and starts the object's own time near 15, or at 0 when
 *   it comes from state 1.
 * Evidence: func_057DF0 changes a clamped global float and func_131B00
 *   returns a per-record float for the default record. LEVEL_22 0x115610 calls
 *   it with the current state byte and 1; the meaning of the four vectors and
 *   of the two states is still unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x114E18
 */

/* LEVEL_22.REL:0x114E18 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { float x, y, z; } Vec3;
typedef struct {
    char pad0[0x9C];
    Vec3 a;
    char pad1[0xB4 - 0xA8];
    Vec3 b;
    char pad2[0xCC - 0xC0];
    Vec3 c;
    char pad3[0xE4 - 0xD8];
    Vec3 d;
    char pad4[0x10D - 0xF0];
    unsigned char flag;
    char pad5[2];
    int word;
    float timer;
} Ext;
typedef struct {
    char pad0[0x45];
    unsigned char state;
    char pad1[0x58 - 0x46];
    Ext *ext;
    char pad2[0x64 - 0x5C];
    int bits;
    char pad3[0x70 - 0x68];
    float time;
} Obj;
extern int D_00153338;
extern float sqrtf(float);
extern void func_057DF0(float);
extern float func_131B00(char *);

static inline void Rescale(Vec3 *v, float s)
{
    float n2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;
    if (!(n2 < 2.384185791015625e-07f)) {
        inv = s / sqrtf(n2);
        v->x = v->x * inv;
        v->y = v->y * inv;
        v->z = v->z * inv;
    }
}
void func_113BC0(Obj *o, int from, int to)
{
    Ext *e;
    unsigned char f = from;
    unsigned char t = to;

    if (f != t) {
        e = o->ext;
        switch (t) {
        case 1:
            o->bits &= ~0x20;
            if (e->flag == 0) {
                Rescale(&e->b, 5.0f);
                Rescale(&e->a, 5.0f);
                Rescale(&e->d, 4.0f);
                Rescale(&e->c, 4.0f);
            }
            break;
        case 2:
            func_057DF0(-1.0f);
            e->word = D_00153338;
            e->timer = func_131B00(0) + 0.5f;
            o->time = 0;
            if (f == 1) {
                o->time = 0;
            } else {
                o->time = (18.0f / STEP);
            }
            break;
        }
        o->state = t;
    }
}
