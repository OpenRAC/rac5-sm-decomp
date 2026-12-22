/* RAC5 role
 * Symbol: func_1BE9C8
 * Name: HandleTimedEnemyEvent
 * Kind: descriptive
 * Subsystem: Enemy / Event handling
 * Confidence: medium
 * Behavior: Handles an event sent to an enemy. Returns 1 while the enemy is
 *   disabled or in states 0x16 to 0x18, unless the event is 7. Events 6 and 7
 *   are forwarded to func_017B58 and event 10 finishes the object. It adds the
 *   time step to a timer, and when the timer reaches the limit read from a
 *   level and difficulty table it finishes the object for event 0xB or
 *   switches it to state 0x16 or 0x17. Otherwise, once the object is at least
 *   60 units old and the reaction flag is set, it switches to state 0x14 or
 *   0x15.
 * Evidence: The Challax level has an event handler with the same structure;
 *   func_1BEE60 receives the current and the next state and func_082F58 tears
 *   down an active object. The meaning of the event codes is inferred from the
 *   calls they cause.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BE9C8; one complete USA placement
 */

/* LEVEL_02.REL:0x1BE9C8 */
typedef struct {
    char pad_00[0x34];
    int source;
    int disabled;
} Info;

typedef struct {
    char pad_00[0xC];
    int count;
    char pad_10[0xC];
} Reaction;

typedef struct {
    char pad_00[0x68];
    Reaction reaction;
    float timer;
    char pad_88[8];
    unsigned char arg;
} Ext;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Info *info;
    Ext *ext;
    char pad_5C[0x14];
    float age;
} Obj;

extern int D_0022F770;
extern float D_0022ED80[][4][4];

extern int func_028A78(void);
extern void func_017B58(Obj *o, int a, int source, int arg);
extern void func_082F58(Obj *o, int notify);
extern void func_015108(Reaction *r, Obj *o, int a, int b, int c);
extern void func_1BEE60(Obj *o, int from, int to);

static __inline__ float Tuning(int column)
{
    return D_0022ED80[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ unsigned char Pick(int near, unsigned char a, unsigned char b)
{
    if (near)
        return a;
    return b;
}

int func_1BE9C8(float step, Obj *o, int code, int react, int a, int b, int c)
{
    Info *info = o->info;
    Ext *e = o->ext;
    Reaction *r;
    float limit;
    int near;
    unsigned char next;

    if ((info->disabled || o->state == 0x16 || o->state == 0x17 || o->state == 0x18) && code != 7)
        return 1;
    limit = Tuning(1);
    if (code == 6 && e->timer < limit) {
        func_017B58(o, 1, info->source, e->arg);
    } else if (code != 7) {
        if (code == 10) {
finish:
            func_082F58(o, 1);
            return 3;
        }
    } else {
        func_017B58(o, 0, info->source, e->arg);
    }
    e->timer += step;
    if (o->state != 9) {
        near = 0;
        if (o->state == 1 || o->state == 3)
            near = 1;
        r = &e->reaction;
        func_015108(r, o, a, b, c);
        r->count = 0;
        if (e->timer >= limit) {
            func_017B58(o, 0, info->source, e->arg);
            if (code == 0xB)
                goto finish;
            next = Pick(near, 0x17, 0x16);
            func_1BEE60(o, o->state, next);
            return 3;
        }
        if (o->state == 0x14 || o->state == 0x15 || o->state == 0x12)
            return 2;
        if (o->age >= 60.0f && react) {
            next = Pick(near, 0x15, 0x14);
            func_1BEE60(o, o->state, next);
        }
    }
    return 2;
}
