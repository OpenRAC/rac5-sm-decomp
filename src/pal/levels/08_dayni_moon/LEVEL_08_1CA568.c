/* RAC5 role
 * Symbol: func_1CA568
 * Name: HandleHazardContacts
 * Kind: inferred
 * Subsystem: Collision / Contact callback
 * Confidence: medium
 * Behavior: Contact callback of a moving object. For every touched object
 *   that is not in its list yet and lies on its path at the contact time, it
 *   reports the contact to func_1FB618, sends the object damage element 2 with
 *   hit class 3 and amount 3, pushes it with the flat motion scaled by 0.59999996
 *   divided by its mass, stores it in the list for 12 frames and emits particles from a
 *   burst record placed at the object, half a unit above the sensor.
 * Evidence: func_220160 and func_2201E8 are the accepted list search and
 *   list insert, the damage call has the parameter order of the accepted
 *   damage callbacks, and func_10DCC8 receives the record, the whole part of
 *   the running count and the time step 0.15625001. The class of the object is not
 *   known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1CBA60
 */

/* LEVEL_08.REL:0x1CBA60 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Obj Obj;

typedef struct {
    float x;
    float y;
} Vec2;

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

typedef struct {
    int pad_00;
    void (*push)(Obj *self, Obj *source, Vec2 *velocity, int a, int b);
    char pad_08[8];
    float mass;
} Body;

typedef struct {
    Obj *target;
    Body *body;
} Touch;

typedef struct {
    char pad_00[0x14];
    float time;
} Contact;

typedef struct {
    char pad_00[0x20];
    int (*damage)(Obj *self, int element, int hitClass, Vec3 *pos, Vec3 *dir, Obj *source, float amount);
} Class;

typedef struct {
    char pad_00[8];
    char known[0x2C];
    Vec3 reach;
    char pad_40[0x14];
    Vec3 motion;
    char pad_60[0x14];
    float pending;
} State;

typedef union {
    State state;
    Touch touches[8];
    struct {
        char pad_00[0x44];
        unsigned char count;
    } sensor;
} Data;

struct Obj {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 pos;
    char pad_3C[4];
    Class *class;
    char pad_44[0x14];
    Data *data;
};

typedef struct {
    Vec3 forward;
    Vec3 up;
    Vec3 right;
    Vec3 pos;
    int flags;
    float size;
    float angle;
    float spread;
    float ground;
    float scale;
    void *profile;
} Burst;

extern int D_00252074;
extern char D_002725B8[];
extern char D_002725D8[];

extern float floorf(float x);
extern int func_220160(char *list, Obj *o);
extern int func_17C948(Vec3 *point, Vec3 *from, void *shape, float time);
extern void func_1FB618(Obj *o, Contact *contacts, unsigned int index, Vec2 *out, int flag);
extern void func_2201E8(char *list, Obj *o, int time);
extern void func_10DCC8(int pool, Burst *burst, int count, float first, float step);

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Flatten(Vec2 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->z;
}

static inline void Scale2(Vec2 *out, Vec2 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
}

static inline void Emit(int pool, Burst *burst, float *pending, float rate, float interval, float least)
{
    float before = *pending;
    float total = before + rate;
    float whole = floorf(total);

    if (whole > least) {
        func_10DCC8(pool, burst, (int)whole, (1.0f - before) * interval, interval);
        *pending = total - whole;
    } else {
        *pending = total;
    }
}

void func_1CA568(Obj *o, Obj *sensor, Contact *contacts)
{
    State *st = &o->data->state;
    unsigned int count = sensor->data->sensor.count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Touch *touch = &sensor->data->touches[i];
        Obj *target = touch->target;
        float time = contacts[i].time;
        Vec2 motion;
        Vec2 push;
        Burst burst;
        State *own;
        Vec3 *at;
        float k;

        if (func_220160(st->known, target) == 0 && func_17C948(&target->pos, &st->reach, D_002725B8, time) != 0) {
            Flatten(&motion, &st->motion);
            func_1FB618(sensor, contacts, i, &motion, 0);
            target->class->damage(target, 2, 3, 0, 0, o, 3.0f);
            k = (0.5f * STEP) / touch->body->mass;
            Scale2(&push, &motion, k);
            touch->body->push(target, o, &push, 0, 0);
            func_2201E8(st->known, target, 12);
            own = &o->data->state;
            at = &target->pos;
            Copy(&burst.forward, (Vec3 *)&o->forward);
            Copy(&burst.up, (Vec3 *)&o->up);
            Copy(&burst.right, (Vec3 *)&o->right);
            burst.pos.x = at->x;
            burst.pos.z = at->z;
            burst.pos.y = sensor->pos.y + 0.5f;
            burst.flags = 0;
            burst.angle = 1.0471976f;
            burst.spread = 0.7853982f;
            burst.size = 0.3f;
            burst.ground = sensor->pos.y;
            burst.scale = 1.0f;
            burst.profile = D_002725D8;
            Emit(D_00252074, &burst, &own->pending, (5.3333335f * STEP), (0.1875f / STEP), 0.0f);
        }
    }
}
