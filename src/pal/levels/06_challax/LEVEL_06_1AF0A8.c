/* RAC5 role
 * Symbol: func_1AF0A8
 * Name: SetRobotHeadMode
 * Kind: inferred
 * Subsystem: Enemies / Robot head
 * Confidence: medium
 * Behavior: Changes the mode of a robot head when it differs from the
 *   current one. Leaving mode 0x1D removes the effect object. Every new mode
 *   from 7 to 0x20 then sets its start values: most start an animation, some
 *   mark the seat of the head in the parent, 0x13 calls the attach function of
 *   the head variant with the target, 0x19 saves position and direction, 0x1D
 *   counts to three before the head goes to mode 0x20 instead, and 0x1E gives
 *   the head a velocity from the path speed. The new mode is stored at the
 *   end.
 * Evidence: The state block is the one TMRobotHeadC::activate
 *   (LEVEL_06:0x1AC988) fills, with the variant index at 0x60 into D_00216498.
 *   func_076908 and func_076738 start an animation, func_076150 creates and
 *   func_076268 removes an object, and the mode is the byte at 0x45 that
 *   LEVEL_06_1AF708 selects. The meaning of the single modes is a reading of
 *   their actions.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1B05A8
 */

/* LEVEL_06.REL:0x1B05A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Seat;

typedef struct {
    char pad00[0x58];
    Seat *seats;
} ParentState;

typedef struct {
    char pad00[0xC];
    float *speed;
} PathPoint;

typedef struct {
    int unk00;
    PathPoint *points;
} Path;

typedef struct {
    Object *parent;
    float target_x;
    float target_z;
    char pad0C[0x24];
    Object *target;
    char pad34[8];
    Path *path;
    char pad40[8];
    float scale;
} Config;

typedef struct {
    char pad00[0x18];
    Vec3 position;
    char pad24[0x10];
    Object *effect;
    Vec3 velocity;
    char pad44[0x18];
    unsigned char bounces;
    unsigned char seat;
    unsigned char point;
    char pad5F;
    unsigned char variant;
    unsigned char old_mode;
} State;

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x1C];
} Class;

struct Object {
    char pad00[0x20];
    Vec3 forward;
    float pad2C;
    Vec3 position;
    float pad3C;
    Class *class;
    char pad44;
    unsigned char mode;
    unsigned char step;
    char pad47[0xD];
    Config *config;
    union {
        State *state;
        Seat *seats;
    } u;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float timer;
};

typedef struct {
    char pad00[0xC];
    void (*attach)(Object *target, Object *object);
    char pad10[8];
    unsigned int animation;
} Variant;

typedef struct {
    char pad00[0x34];
    Class *classes;
    unsigned int count;
} World;

extern struct {
    World *world;
} D_001F5990;
extern Variant D_00216498[2];

extern void func_15BA68(Object *parent, int seat);
extern void func_15BBE0(Object *parent, int seat);
extern float func_025378(void);
extern Object *func_076150(Class *class, unsigned int id, Object *at, int flags);
extern void func_076268(Object *object, int notify);
extern void func_076738(Object *object, float time, unsigned int animation);
extern void func_076908(Object *object, unsigned int animation, float blend, int flags, int restart, float time);

static inline Class *FindClass(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_001F5990.world->count; i++) {
        if (D_001F5990.world->classes[i].key == key)
            return &D_001F5990.world->classes[i];
    }
    return 0;
}

static inline Object *Create(unsigned int key, unsigned int id, Object *at)
{
    Class *class = FindClass(key);

    if (class == 0)
        return 0;
    return func_076150(class, id, at, 0xFF);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline Seat *GetSeat(Object *parent, int seat)
{
    return &parent->u.seats[seat];
}

void func_1AF0A8(Object *object, unsigned int mode)
{
    Config *config = object->config;
    State *state = object->u.state;

    if (object->mode == mode)
        return;
    if (object->mode == 0x1D) {
        if (state->effect) {
            func_076268(state->effect, 1);
            state->effect = 0;
        }
        object->flags &= ~0x800;
    }
    switch (mode) {
    case 0xB:
        func_076738(object, 0.0f, 0);
        break;
    case 7:
        func_076738(object, 0.0f, 7);
        if (config->parent)
            GetSeat(config->parent, state->seat)->flags |= 4;
        break;
    case 8:
        func_076908(object, 8, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        func_076908(object, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 0xA:
        func_076738(object, 0.0f, 0);
        object->flags |= 0x800;
        break;
    case 0xC:
        func_076908(object, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 0xD:
        func_076908(object, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 0xE:
        config->scale *= 1.5f;
        func_076908(object, 10, 0.125f, 0, 1, 0.0f);
        break;
    case 0xF:
        func_076908(object, 2, 0.125f, 0, 1, 0.0f);
        func_15BA68(config->parent, state->seat);
        break;
    case 0x11:
        object->step = 0;
        func_076908(object, 3, 0.125f, 0, 1, 0.0f);
        break;
    case 0x12:
        func_076908(object, 0, 0.125f, 0, 1, 0.0f);
        object->timer = func_025378();
        break;
    case 0x13:
        {
            Variant *variant = &D_00216498[state->variant];

            variant->attach(config->target, object);
        }
        if (config->parent)
            GetSeat(config->parent, state->seat)->flags |= 4;
        config->target_x = config->target->position.x;
        config->target_z = config->target->position.z;
        func_076908(object, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 0x14:
        object->flags |= 8;
        if (state->seat != 0xFF && (GetSeat(config->parent, state->seat)->flags & 1))
            func_15BBE0(config->parent, state->seat);
        func_076908(object, 4, 0.125f, 0, 1, 0.0f);
        break;
    case 0x15:
        object->flags |= 0x40000;
        func_076908(object, 6, 0.125f, 0, 1, 0.0f);
        break;
    case 0x16:
        object->timer = 3.0f;
        func_076908(object, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 0x17:
        func_076908(object, 2, 0.125f, 0, 1, 0.0f);
        break;
    case 0x19:
        Copy(&state->position, &object->position);
        Copy(&state->velocity, &object->forward);
        func_076908(object, D_00216498[state->variant].animation, 0.125f, 0, 1, 0.0f);
        GetSeat(config->parent, state->seat)->flags |= 4;
        break;
    case 0x1C:
        func_076908(object, 8, 1.0f, 0, 0, 0.0f);
        object->timer = 0.0f;
        object->flags |= 0x400;
        Set(&state->velocity, 0.0f, -0.02f, 0.0f);
        break;
    case 0x1D:
        object->flags |= 0x400;
        if (++state->bounces > 3) {
            object->mode = 0x20;
            return;
        }
        object->flags |= 0x840;
        object->color = 0xFFFF0000;
        object->timer = 0.0f;
        state->old_mode = object->mode;
        Copy(&state->position, &object->position);
        state->effect = Create(0x69657FF4, 0x720FC33F, object);
        state->effect->flags |= 0x40;
        state->effect->color = 0x33FFFFFF;
        break;
    case 0x1E: {
        float speed;

        func_076908(object, 13, 0.125f, 0, 1, 0.0f);
        object->step = 0;
        state->velocity.y = (0.15f * STEP);
        speed = *config->path->points[state->point].speed * 0.04f;
        state->velocity.x = speed * object->forward.x;
        state->velocity.z = speed * object->forward.z;
        object->timer = 0.0f;
        break;
    }
    case 0x1F:
        object->step = 0;
        break;
    case 0x18:
        func_076908(object, 16, 0.125f, 0, 1, 0.0f);
        break;
    case 0x20:
        break;
    }
    object->mode = mode;
}
