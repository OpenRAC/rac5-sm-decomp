/* RAC5 role
 * Symbol: func_180648
 * Name: StepCratePickup
 * Kind: descriptive
 * Subsystem: Actors / Movement
 * Confidence: high
 * Behavior: Moves a crate pickup vertically and reduces its velocity by 0.048. Corrects
 *   overshoot at the limit and reports the actual change in height through an optional
 *   output.
 * Evidence: Both ammo and health crate updates use this routine. Kind one calls
 *   FindObjectOneStepBelow to choose state one or three.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x181A30
 */
struct State {
    int result;
    float vel;
    float limit;
    float pos;
};
struct Obj {
    char pad0[0x34];
    float dist;
    char pad38[0xD];
    unsigned char mode;
    unsigned char kind;
    char pad47[0xD];
    struct State *state;
};
extern void func_1809E0(struct Obj *o);
extern int func_17FF98(struct Obj *o);
extern void func_180768(struct Obj *o);

void func_180648(struct Obj *o, float *out)
{
    struct State *s = o->state;
    float prev;

    if (out)
        *out = 0;
    if (s->limit == 0.0f) {
        func_1809E0(o);
        return;
    }
    prev = o->dist;
    s->pos -= s->vel;
    o->dist += s->vel;
    s->vel += -0.048f;
    if (s->pos >= s->limit) {
        o->dist += s->pos - s->limit;
        if (o->kind == 1) {
            s->result = func_17FF98(o);
            if (s->result)
                o->mode = 1;
            else
                o->mode = 3;
        } else {
            o->mode = 1;
        }
        func_180768(o);
    }
    if (out)
        *out = o->dist - prev;
}
