/* RAC5 role
 * Symbol: func_1469C0
 * Name: SetSwarmActorMode
 * Kind: descriptive
 * Subsystem: Weapons / Swarm actors
 * Confidence: high
 * Behavior: Puts a swarm actor into a mode from 0 to 16. Nothing happens
 *   when the mode is already set and the force flag is clear. Depending on the
 *   mode it starts an animation, draws a random timer, stops the surface
 *   motion, chooses a walk goal five units away in a random direction or at
 *   the followed bone, picks a random jump direction, or sets an object flag;
 *   then it stores the mode byte. Returns nothing.
 * Evidence: LEVEL_01:0x139E60 creates these actors and enters mode 16; the
 *   bite, approach and attack updates call this body with their next mode.
 *   func_080188 and func_080088 start animations, func_131D80 maps a step onto
 *   the surface, func_146970 refreshes the matrix of the followed bone. The
 *   names of the single modes are not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1469C0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1469C0 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec2 flat;
    Vec3 normal;
    float contact;
    float depth;
    char pad1C[0x10];
    Vec2 drift;
    Vec2 velocity;
    float speed;
} Surface;

typedef struct {
    char pad00[0x1C];
    Surface surface;
    char pad5C[4];
    Vec3 goal;
    char pad6C[4];
    int timer;
    int bone;
    char pad78[0x54];
    Vec3 bonePosition;
    char padD8[0xC];
    int cooldown;
} State;

typedef struct {
    char pad00[8];
    float speed;
} Animation;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    void *model;
    unsigned char index;
    unsigned char mode;
    unsigned char step;
    char pad47;
    Animation *animation;
    char pad4C[0xC];
    State *state;
    char pad5C[8];
    unsigned int flags;
} Obj;

extern Vec3 D_002317F8;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float func_07FE88(Obj *obj, unsigned int index);
extern float func_080088(Obj *obj, unsigned int index);
extern void func_080188(Obj *obj, unsigned int index, float blend, int loop, int restart, float start);
extern int func_0802A0(Obj *obj);
extern void func_131D80(Vec3 *out, Surface *surface, Vec2 *step);
extern void func_146970(Obj *obj);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ int RandomUpTo(int limit)
{
    return rand() % limit;
}

static __inline__ void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static __inline__ void Scale2(Vec2 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static __inline__ void Scale3(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Flatten(Vec2 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Play(Obj *obj, int index, float start)
{
    func_080188(obj, index, 0.15000000596046448f, 0, 1, start);
}

static __inline__ void Stop(Surface *surface)
{
    surface->velocity.x = 0.0f;
    surface->velocity.z = 0.0f;
    surface->speed = 0.0f;
    surface->drift.x = 0.0f;
    surface->drift.z = 0.0f;
}

static __inline__ void StopMotion(Surface *surface)
{
    surface->velocity.x = 0.0f;
    surface->velocity.z = 0.0f;
    surface->speed = 0.0f;
}

static __inline__ void ResetIdle(Obj *obj)
{
    State *state = obj->state;

    state->timer = RandomInt(30, 60);
    Stop(&state->surface);
    if (state->bone)
        func_146970(obj);
}

static __inline__ void ResetWalk(Obj *obj)
{
    State *state = obj->state;

    obj->step = 0;
    Stop(&state->surface);
    if (state->bone)
        func_146970(obj);
}

static __inline__ void ResetTurn(Obj *obj)
{
    State *state = obj->state;

    obj->step = 0;
    StopMotion(&state->surface);
    if (state->bone)
        func_146970(obj);
}

void func_1469C0(Obj *obj, unsigned char mode, int force)
{
    State *state;

    if (mode == obj->mode && !force)
        return;
    state = obj->state;
    switch (mode) {
    case 0:
        if (force)
            func_080088(obj, 0);
        else if (func_0802A0(obj) != 0)
            Play(obj, 0, 0.0f);
        ResetIdle(obj);
        break;
    case 4:
    case 5:
        if (force)
            func_080088(obj, 2);
        else if (func_0802A0(obj) != 2)
            Play(obj, 2, 0.0f);
        break;
    case 7: {
        float start = 0.0f;

        Play(obj, 4, start);
        ResetTurn(obj);
        break;
    }
    case 8:
    case 9: {
        float start;

        state->timer = RandomUpTo(59) + 1;
        obj->animation->speed = 0.0f;
        start = 0.0f;
        Play(obj, 9, start);
        ResetWalk(obj);
        break;
    }
    case 1: {
        Vec2 step;
        float angle;

        state->timer = RandomUpTo(30) + 15;
        angle = (float)rand() * 4.656612873077393e-10f * 2.0f * 3.1415927410125732f;
        step.x = cosf(angle);
        step.z = sinf(angle);
        Scale2(&step, 5.0f);
        func_131D80(&state->goal, &state->surface, &step);
        Add(&state->goal, &state->goal, (Vec3 *)&obj->position);
        Play(obj, 1, 0.0f);
        break;
    }
    case 2:
        obj->step = 0;
        if (state->bone)
            Copy(&state->goal, &state->bonePosition);
        else
            Copy(&state->goal, (Vec3 *)&obj->position);
        state->timer = 0;
        Play(obj, 5, 0.0f);
        break;
    case 3:
        Play(obj, 7, 0.0f);
        break;
    case 14:
        obj->step = 0;
        obj->flags |= 0x1000000;
        Play(obj, 5, 0.0f);
        break;
    case 15:
        RandomDirection(&state->goal);
        Scale3(&state->goal, 0.30000001192092896f);
        state->timer = RandomInt(1, 90);
        Flatten(&state->surface.flat, &D_002317F8);
        Copy(&state->surface.normal, &D_002317F8);
        state->surface.contact = 0.0f;
        state->surface.depth = 0.0f;
        func_080188(obj, 8, 0.15000000596046448f, 1, 0, RandomFloat(0.0f, func_07FE88(obj, 8)));
        break;
    case 12:
        state->cooldown = 60;
        break;
    case 16:
        obj->flags |= 0x20;
        break;
    }
    obj->mode = mode;
}
