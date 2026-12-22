/* RAC5 role
 * Symbol: func_14DCA8
 * Name: UpdateObjectState
 * Kind: descriptive
 * Subsystem: Multiplayer / Object state machine
 * Confidence: medium
 * Behavior: Dispatches on the object's state byte and runs that state's
 *   update helpers with the time step. In state 0 it also calls func_14F288
 *   when the object's timer passes 1 while one byte of the linked record is
 *   set, or passes 30 while the other byte is clear. State 4 moves to state 5
 *   when func_14E890 succeeds, and state 6 returns to state 0.
 * Evidence: The state byte at 0x45, the timer at 0x70 and the linked record
 *   at 0x58 are read directly; func_14DE68 looks up a nearby object and
 *   reports whether one was within reach. The names of the individual states
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14DCA8; one complete USA placement
 */

/* LEVEL_17.REL:0x14DCA8 */
typedef unsigned char u8;

typedef struct {
    char pad0[0x40];
    unsigned int flags;
    char pad44[4];
    u8 b48;
    u8 b49;
} Aux;

typedef struct {
    char pad0[0x45];
    u8 state;
    char pad46[0x12];
    Aux *aux;
    char pad5c[0x14];
    float f70;
} Obj;

extern void func_14E9D8(Obj *o, float dt);
extern int func_14DE68(Obj *o);
extern void func_14F288(Obj *o);
extern int func_14DFC0(Obj *o);
extern int func_14E970(Obj *o);
extern void func_14F110(Obj *o);
extern void func_14F148(Obj *o);
extern int func_14E890(Obj *o, float dt);
extern void func_14EAF0(Obj *o);
extern void func_14F1F0(Obj *o, float dt);
extern void func_14F2E8(Obj *o, float dt);

static inline int IdleTooLong(Aux *aux, float time)
{
    int idle = aux->b49 == 0;
    int late = 30.0f < time;

    return late & idle;
}

void func_14DCA8(Obj *o, float dt)
{
    unsigned int s = o->state;
    Aux *aux = o->aux;

    if (s == 0) {
        float f;

        func_14E9D8(o, dt);
        if (func_14DE68(o))
            return;
        f = o->f70;
        if ((aux->b48 != 0 && 1.0f < f) || IdleTooLong(aux, f))
            func_14F288(o);
    } else if (s == 3) {
        aux->flags |= 2;
        func_14DE68(o);
    } else if (s == 1) {
        if (func_14DFC0(o))
            return;
        if (func_14E970(o))
            return;
        aux->flags |= 2;
        func_14F110(o);
        func_14F148(o);
    } else if (s == 4) {
        func_14DE68(o);
        if (func_14E890(o, dt) == 0)
            return;
        func_14EAF0(o);
        o->state = 5;
    } else if (s == 5) {
        func_14F1F0(o, dt);
        func_14E9D8(o, dt);
        func_14DE68(o);
    } else if (s == 6) {
        o->state = 0;
    } else if (s == 2) {
        func_14F2E8(o, dt);
    }
}
