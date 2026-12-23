/* RAC5 role
 * Symbol: func_036DA8
 * Name: HandleCharacterHit
 * Kind: descriptive
 * Subsystem: Multiplayer / Character damage
 * Confidence: high
 * Behavior: Reacts to a hit on a multiplayer character. It returns 0 when
 *   the character cannot be hurt and 1 when the character is already in one of
 *   its death states or a shield object takes the hit; a hook may answer
 *   first. Otherwise it lowers the health, chooses a death reaction and
 *   returns 3 when the health is zero, or starts a short immunity, stores the
 *   push direction and calls the hurt reaction for the current state and
 *   returns 2.
 * Evidence: The amount is subtracted from the value at 0x96C, which is held
 *   at zero; the hook at 0xFEC and the class method at 0x20 take the same
 *   arguments as this function; the push direction at 0x974 is normalized. The
 *   state numbers and hit kinds are only known by the functions they select,
 *   func_05D088, func_04C958, func_055D10, func_04F248, func_04BAC8 and
 *   func_03AA58.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x036DA8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x036DA8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    int (*hit)(Obj *o, int kind, int force, Vec3 *position, Vec3 *direction, Obj *source, float amount);
} Class;

typedef int (*HitHook)(Obj *o, float *amount, int *kind, int *force, Vec3 *position, Vec3 *direction, Obj *source);

struct Obj {
    char pad000[0x30];
    Vec3 pos;
    char pad03C[4];
    Class *class;
    char pad044[0x20];
    unsigned int flags;
    char pad068[0x98];
    short state;
    short next_state;
    char pad104[4];
    short timer108;
    short timer10A;
    char pad10C[0x5C];
    int busy;
    char pad16C[0x40C];
    float stagger;
    float stagger_time;
    char pad580[0x1C];
    Obj *carried;
    char pad5A0[0x34];
    Obj *shield;
    char pad5D8[0x388];
    unsigned long mode;
    char pad968[4];
    float health;
    char pad970[4];
    Vec3 push;
    char pad980[4];
    unsigned int immune;
    char pad988[8];
    unsigned char strong;
    char pad991[0x107];
    float height;
    char padA9C[0x550];
    HitHook hook;
};

extern char D_001D5390[];
extern unsigned char D_001D0F34;
extern float D_0019585C;

extern float sqrtf(float x);
extern unsigned int func_18A360(float x);
extern void func_025A08(void);
extern void func_0257A0(void);
extern int func_034708(void *p);
extern void func_05CF28(Obj *o, int flag);
extern void func_037E40(Obj *o, int state);
extern void func_05D088(Obj *o);
extern void func_04C958(Obj *o);
extern void func_055D10(Obj *o);
extern void func_04F248(Obj *o);
extern void func_04BAC8(Obj *o);
extern void func_03AA58(Obj *o);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static inline int IsHandled(int result)
{
    return result != -1;
}

/* Calls the damage method of another object with the same hit. */
#define PASS_HIT(target, kind, force, position, direction, source, amount) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 408 of 471 words differ */ \
        (target)->class->hit(target, kind, force, position, direction, source, amount); \
    } while (0)

static inline void LoseHealth(Obj *o, float amount)
{
    o->health -= amount;
    if (o->health < 0.0f)
        o->health = 0.0f;
}

int func_036DA8(Obj *o, float amount, int kind, int force, Vec3 *position, Vec3 *direction, Obj *source)
{
    int result;
    float loss;

    if (!(o->mode & (1UL << 47)) || o->immune != 0)
        return 0;
    if (o->state >= 0x29 && o->state <= 0x32)
        return 1;
    if (o->hook != 0) {
        result = o->hook(o, &amount, &kind, &force, position, direction, source);
        if (IsHandled(result))
            return result;
    }
    func_025A08();
    /* a shield takes the whole hit, else the amount left by the hook is lost */
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 2 of 471 words differ */
        if (o->shield != 0) {
            PASS_HIT(o->shield, kind, force, position, direction, source, amount);
            return 1;
        }
        loss = amount;
    } while (0);
    LoseHealth(o, loss);
    D_001D0F34 = 1;
    if (o->health == 0.0f) {
        if (o->state == 0x23)
            func_05CF28(o, 0);
        if (o->state != 0x21) {
            if (kind == 3 || kind == 12)
                func_037E40(o, 0x2B);
            else
                o->next_state = 0x2A;
        } else {
            o->timer108 = 10;
            o->timer10A = 10;
        }
        func_0257A0();
        if (o->carried != 0)
            o->carried->flags |= 8;
        return 3;
    }
    o->immune = func_18A360(D_0019585C * 0.016667f * 60.0f);
    if (kind == 1) {
        if (func_034708(D_001D5390) & 0xFF)
            Negate(&o->push, direction);
        else
            Copy(&o->push, direction);
        Normalize(&o->push);
        o->strong = 0;
    }
    if (kind == 0 || kind == 13) {
        if (func_034708(D_001D5390) & 0xFF)
            Sub(&o->push, position, &o->pos);
        else
            Sub(&o->push, &o->pos, position);
        Normalize(&o->push);
        o->strong = 0;
    }
    if (kind == 2) {
        if (func_034708(D_001D5390) & 0xFF)
            Sub(&o->push, position, &o->pos);
        else
            Sub(&o->push, &o->pos, position);
        Normalize(&o->push);
        o->strong = 1;
    }
    if (kind == 10) {
        o->health = 0.0f;
        func_037E40(o, 0x29);
        return 3;
    }
    o->stagger_time = 0.0f;
    if (o->stagger < 2.0f)
        return 2;
    if (o->state == 0x3F || o->state == 0x41 || o->state == 0x4A)
        return 2;
    if (o->state == 0x23) {
        func_05D088(o);
        return 2;
    }
    if (o->state == 0x1F) {
        func_04C958(o);
        return 2;
    }
    if (o->state == 0x21) {
        func_055D10(o);
        return 2;
    }
    if (o->state == 0x37) {
        func_04F248(o);
        return 2;
    }
    if (o->state == 0x1B || o->height != o->stagger_time) {
        func_04BAC8(o);
        return 2;
    }
    if (kind == 3 || kind == 12) {
        o->next_state = 0x42;
    } else if (o->busy != 0) {
        o->next_state = 0x15;
    } else if (kind == 9) {
        o->next_state = 0x44;
        Copy(&o->push, direction);
        Normalize(&o->push);
    } else if (force != 0) {
        o->next_state = 0x14;
    }
    func_03AA58(o);
    return 2;
}
