/* USA LEVEL_17.REL:0x166510, test a movement segment and dispatch contacts. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object Object;
typedef struct Player Player;

typedef struct Definition {
    char pad00[0x20];
    int (*damage)(Object *, int, int, const Vec3 *, Vec3 *, Object *, float);
} Definition;

typedef struct Config {
    char pad00[0x14];
    void *collision;
    char pad18[4];
    unsigned char active;
} Config;

typedef struct State {
    char pad00[0xC];
    unsigned short flags;
} State;

struct Object {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x24];
    Definition *definition;
    char pad44[0x10];
    Config *config;
    State *state;
};

struct Player {
    char pad00[0x59C];
    Object *owner;
};

typedef struct Settings {
    char pad00[4];
    float damage;
    char pad08[0x18];
} Settings;

extern Vec3 D_001C01C8;
extern int D_001C3920;
extern Settings D_001C2160[];
extern Player *D_00195714;
extern float sqrtf(float);
extern int func_01E640(float, float *, float *, const Vec3 *, Vec3 *, int, int, int);
extern unsigned int func_01A5D0(float, Object **, int, const Vec3 *, Vec3 *,
                                int, int, unsigned int, int);
extern void func_125460(void);
extern int func_035DB0(char *);
extern int func_021FE0(void *, int, int);
extern void func_1663D0(Object *, int, int);

static __inline__ void difference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float direction(Vec3 *v, const Vec3 *from, const Vec3 *to,
                                  const Vec3 *fallback)
{
    float length, inv;

    difference(v, to, from);
    length = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length < 2.384185791015625e-7f) {
        if (fallback)
            *v = *fallback;
        return 0.0f;
    }
    length = sqrtf(length);
    inv = 1.0f / length;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return length;
}

int func_166510(Object *object, const Vec3 *from, const Vec3 *to)
{
    Config *config = object->config;
    State *state = object->state;
    Vec3 delta, normal;
    float hit[8], result;
    float length = direction(&delta, from, to, 0);

    if (!func_01E640(length, &result, hit, from, &delta, 0x29, 0, 0)) {
        Object *contacts[32];
        unsigned int count, i;
        int different_class = 0;

        if (config->collision)
            func_125460();
        state->flags |= 8;
        length = direction(&delta, from, to, &D_001C01C8);
        count = func_01A5D0(length, contacts, 32, from, &delta, 0x129, 0x101,
                           0xFFFF, 1);
        state->flags &= ~8;
        if (config->collision)
            func_125460();
        for (i = 0; i < count; ++i) {
            Object *target = contacts[i];
            Definition *def = target->definition;

            if (def == object->definition)
                continue;
            different_class = 1;
            if (def && def->damage) {
                difference(&delta, to, from);
                def->damage(target, 1, 1, from, &delta, object,
                            D_001C2160[D_001C3920 - 0x10].damage);
                if (target == D_00195714->owner &&
                    func_035DB0((char *)D_00195714) &&
                    func_021FE0((void *)7, 0x10, -1)) {
                    config->active = 0;
                }
            }
        }
        if (!different_class)
            return 0;
    }
    normal.x = -object->up.x;
    normal.y = -object->up.y;
    normal.z = -object->up.z;
    func_1663D0(object, (int)to, (int)&normal);
    return 1;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1000/1020 bytes and 235 differing words. First difference at +0x0.
 * Identify the collision-query output layout and corroborate the empty helper call contract.
 */
