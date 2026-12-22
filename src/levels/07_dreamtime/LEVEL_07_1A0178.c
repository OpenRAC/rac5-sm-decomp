/* RAC5 role
 * Symbol: func_1A0178
 * Name: PathCamera_Start
 * Kind: descriptive
 * Subsystem: Dreamtime / Path camera
 * Confidence: medium
 * Behavior: First update of an object that travels along a point path. It
 *   picks the first or the last segment by a direction flag and stores the
 *   next point index, copies a starting vector from D_0022CB78, places the
 *   object on the first point of the segment and turns it toward the second
 *   with an orthonormal frame built from the up vector D_0022CB88. It clears
 *   the time, stores the second point as target, sets the hero state and
 *   previous state to 0x52 and updates the hero's two linked objects.
 * Evidence: The frame is built with the usual normalize and cross product
 *   steps and written to the four rows of the object. D_0024AA40 is the hero
 *   record with its state halfwords at 0x100 and 0x102. The word camera is
 *   inferred from the call of func_089EB8 and the fixed hero state; it is not
 *   confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1A0178; one complete USA placement
 */

/* LEVEL_07.REL:0x1A0178 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float w;
} PathPoint;

typedef struct {
    char pad00[4];
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x10];
    Path *path;
} Config;

typedef struct {
    char pad00[0x18];
    Vec3 target;
    char pad24[0x18];
    Vec3 velocity;
    float time;
    char pad4C[0x3C];
    unsigned char forward;
    unsigned char next;
} State;

typedef struct {
    Vec3 side;
    float sideW;
    Vec3 up;
    float upW;
    Vec3 direction;
    float directionW;
    Vec3 position;
    char pad3C[0x18];
    Config *config;
    State *state;
    char pad5C[0x14];
    int busy;
} Object;

typedef struct {
    char pad000[0x100];
    short state;
    short previousState;
    char pad104[0x4A8];
    void *shadow;
    void *weapon;
} Player;

extern Vec3 D_0022CB78;
extern Vec3 D_0022CB88;
extern Player D_0024AA40;

extern float sqrtf(float x);
extern void func_06B748(Player *player, int flag);
extern int func_06B888(Player *player);
extern void func_07ECC0(void *object, float time, unsigned int index);
extern void func_089EB8(unsigned int value);
extern void func_188628(void *object);

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ float Length2(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length2 = Length2(v);

    if (!(length2 < 2.3841858e-07f))
        Scale(v, 1.0f / sqrtf(length2));
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void LookAt(Object *object, Vec3 *from, Vec3 *to, Vec3 *up)
{
    Copy(&object->position, from);
    Sub(&object->direction, to, &object->position);
    Normalize(&object->direction);
    object->directionW = 0.0f;
    Cross(&object->side, up, &object->direction);
    object->sideW = 0.0f;
    Normalize(&object->side);
    Cross(&object->up, &object->direction, &object->side);
    object->upW = 0.0f;
}

void func_1A0178(Object *object)
{
    State *state = object->state;
    Config *config = object->config;
    PathPoint *to;
    PathPoint *from;
    Path *path;

    object->busy = 0;
    func_089EB8(0);
    path = config->path;
    if (state->forward) {
        from = path->points;
        to = &path->points[1];
        state->next = 1;
    } else {
        to = &path->points[path->count - 1];
        from = to - 1;
        state->next = path->count - 2;
    }
    Copy(&state->velocity, &D_0022CB78);
    LookAt(object, &from->position, &to->position, &D_0022CB88);
    state->time = 0.0f;
    Copy(&state->target, &to->position);
    D_0024AA40.state = 0x52;
    D_0024AA40.previousState = 0x52;
    func_07ECC0(D_0024AA40.weapon, 0.0f, 0);
    func_188628(D_0024AA40.shadow);
    if (func_06B888(&D_0024AA40))
        func_06B748(&D_0024AA40, 0);
}
