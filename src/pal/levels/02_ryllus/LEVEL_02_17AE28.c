/* RAC5 role
 * Symbol: func_17AE28
 * Name: DropReleasedObject
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Releases the held handle and moves by the old velocity. Reduces vertical
 *   velocity by 0.12 and enters state two on landing.
 * Evidence: A negative remaining height is subtracted from Y to undo the overshoot.
 *   Landing also resets the timer.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x17C1A8
 */
typedef struct {
    char pad00[0xC];
    float vel[3];
    float t18;
} Phys;

typedef struct {
    int handle;
} Hold;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x9];
    unsigned char state;
    char pad46[0xE];
    Phys *phys;
    Hold *hold;
    char pad5C[8];
    int flags;
    char pad68[8];
    float f70;
} Obj;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020B358;
extern void func_09DF10(int handle);

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Add3(float *d, float *s)
{
    d[0] = d[0] + s[0];
    d[1] = d[1] + s[1];
    d[2] = d[2] + s[2];
}

void func_17AE28(Obj *o)
{
    float v[3];
    Hold *h = o->hold;
    Phys *p = o->phys;
    float t;

    if (h->handle != 0) {
        if (h->handle == (int)D_0020B358.record) {
            D_0020B358.record = 0;
        } else {
            func_09DF10(h->handle);
        }
        h->handle = 0;
    }
    Copy3(v, p->vel);
    p->vel[1] = p->vel[1] - 0.12f;
    Add3(o->pos, v);
    t = p->t18 + v[1];
    p->t18 = t;
    if (t < 0.0f) {
        o->pos[1] = o->pos[1] - t;
        p->t18 = 0.0f;
        o->f70 = 0.0f;
        o->state = 2;
        o->flags |= 0x8000000;
    }
}
