/* RAC5 role
 * Symbol: func_1C1F78
 * Name: SweepProjectileMove
 * Kind: descriptive
 * Subsystem: Weapons / Projectiles
 * Confidence: medium
 * Behavior: Traces a moving object from one point to another. When the world
 *   test finds nothing it collects the objects on the line, calls the damage
 *   callback of every one that has another model than the moving object, and
 *   clears a flag of the moving object when the player was hit and one more
 *   test succeeds. When the world or any such object was hit it reverses the
 *   velocity, passes it to func_1C1E38 and returns 1; otherwise it returns 0.
 * Evidence: func_021710 receives the start, the unit direction and the
 *   length of the move; func_01D328 fills a list of up to 32 objects whose
 *   damage callback is read from the model; D_0022EDA0 supplies the damage for
 *   the current level and slot, and D_002095A4 holds the current player
 *   object. The meaning of flag bit 8 set around the search is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1C1F78; one complete USA placement
 */

/* LEVEL_02.REL:0x1C1F78 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x14];
    void *linked;
    char pad_18[4];
    unsigned char active;
} Params;

typedef struct {
    char pad_00[0x0C];
    unsigned short flags;
} State;

typedef struct {
    char pad_00[0x20];
    int (*damage)(Object *object, int kind, int amount, Vec3 *from, Vec3 *direction, Object *source, float value);
} Model;

struct Object {
    char pad_00[0x10];
    Vec3 velocity;
    char pad_1C[0x24];
    Model *model;
    char pad_44[0x10];
    Params *params;
    State *state;
};

typedef struct {
    char pad_00[0x59C];
    Object *current;
} Player;

extern Vec3 D_0022CE08;
extern Player *D_002095A4;
extern int D_0022F770;
extern float D_0022EDA0[][4][4];
extern float sqrtf(float x);
extern int func_021710(float *distance, char *hit, Vec3 *from, Vec3 *direction, int mask, int a, int b, float length);
extern void func_1BEC38(void *object, int mask, int bits);
extern unsigned int func_01D328(Object **list, int count, Vec3 *from, Vec3 *direction, int a, int b, int c, int d, float length);
extern int func_028A78(void);
extern int func_03EBA0(Player *player);
extern int func_0255F8(int kind, int a, int b);
extern void func_1C1E38(Object *object, Vec3 *position, Vec3 *direction);

static __inline__ float GetTuning(int column)
{
    return D_0022EDA0[D_0022F770 - 1][func_028A78()][column];
}

static __inline__ Vec3 *Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    return out;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Normalize(Vec3 *v)
{
    float square, length, scale;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 2.384185791015625e-07f) {
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float NormalizeTo(Vec3 *out, const Vec3 *in, const Vec3 *fallback)
{
    float square, length, scale;
    const Vec3 *v = in;

    square = in->x * in->x + in->y * in->y + in->z * in->z;
    if (square < 2.384185791015625e-07f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return length;
}

static __inline__ float SafeDirection(Vec3 *out, const Vec3 *in)
{
    return NormalizeTo(out, in, &D_0022CE08);
}

static __inline__ unsigned int CollectTargets(Object **list, Vec3 *from, Vec3 *direction, float length)
{
    return func_01D328(list, 32, from, direction, 0x129, 0x101, 0xFFFF, 1, length);
}

int func_1C1F78(Object *object, Vec3 *from, Vec3 *to)
{
    char hit[32];
    Vec3 direction;
    Vec3 back;
    Object *list[32];
    Vec3 delta;
    Vec3 unit;
    float distance;
    Params *params = object->params;
    State *state = object->state;
    float length;
    unsigned int count, i;
    int found;

    Sub(&direction, to, from);
    length = Normalize(&direction);
    found = func_021710(&distance, hit, from, &direction, 0x29, 0, 0, length) != 0;
    if (!found) {
        if (params->linked != 0) {
            func_1BEC38(params->linked, -1, 8);
        }
        state->flags |= 8;
        Sub(&delta, to, from);
        length = SafeDirection(&unit, &delta);
        count = CollectTargets(list, from, &unit, length);
        state->flags &= ~8;
        if (params->linked != 0) {
            func_1BEC38(params->linked, -9, 0);
        }
        found = 0;
        if (count == 0) {
            return 0;
        }
        for (i = 0; i < count; i++) {
            Object *target = list[i];

            if (target->model != object->model) {
                found = 1;
                if (target->model != 0 && target->model->damage != 0) {
                    Sub(&delta, to, from);
                    target->model->damage(target, 1, 1, from, &delta, object, GetTuning(1));
                    if (target == D_002095A4->current) {
                        if (func_03EBA0(D_002095A4) != 0) {
                            if (func_0255F8(7, 0x10, -1) != 0) {
                                params->active = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    if (!found) {
        return 0;
    }
    Negate(&back, &object->velocity);
    func_1C1E38(object, to, &back);
    return 1;
}
