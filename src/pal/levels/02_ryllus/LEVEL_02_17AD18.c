/* RAC5 role
 * Symbol: func_17AD18
 * Name: ReleaseAndFadeEffect
 * Kind: descriptive
 * Subsystem: Effects / Timed object effects
 * Confidence: high
 * Behavior: Drops the held reference, reduces alpha by 13.6 when possible and requests
 *   removal once the timer reaches 18.75.
 * Evidence: A reference equal to the shared active particle is cleared directly. Other
 *   references go through func_09DF10.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x17C098
 */
struct Holder {
    void *held;
};
struct Obj {
    char pad0[0x58];
    struct Holder *holder;
    char pad5C[0xC];
    unsigned int packed;
    char pad6C[4];
    float timer;
};
struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_0020B358;
extern void func_09DF10(void *p);
extern unsigned int func_1FFF10(float x);
extern void func_082F58(struct Obj *o, int a);

void func_17AD18(struct Obj *o)
{
    struct Holder *h = o->holder;
    unsigned int v;
    float f;
    float t;

    if (h->held) {
        if (h->held == D_0020B358.record)
            D_0020B358.record = 0;
        else
            func_09DF10(h->held);
        h->held = 0;
    }
    f = (float)(o->packed >> 24) - 13.6f;
    if (f >= 0.0f) {
        v = o->packed;
        o->packed = (func_1FFF10(f) << 24) | (v & 0xFFFFFF);
    }
    t = o->timer + 1.0f;
    o->timer = t;
    if (t >= 18.75f)
        func_082F58(o, 1);
}
