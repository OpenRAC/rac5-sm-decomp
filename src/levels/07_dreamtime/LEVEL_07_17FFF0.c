/* RAC5 role
 * Symbol: func_17FFF0
 * Name: FlyingCar::activate
 * Kind: recovered
 * Subsystem: Level objects / Dream sequence traffic
 * Confidence: high
 * Behavior: Clears the state of the car, stores the start angle, the origin,
 *   the up axis and the velocity per frame, changes the sway angles of the
 *   parameters from degrees to radians and turns the path offset into an
 *   address. In mode 3 it places the car on a circle around the origin and
 *   advances its angle; in mode 4 with the reverse flag it starts at the far
 *   end and turns the frame of the car round. It then applies the sway, sets
 *   the color and starts or looks up the sound, and returns 1.
 * Evidence: The class method table names this body FlyingCar::activate. The
 *   speed is divided by 30 frames, the sine and cosine of the stored angle are
 *   scaled by the second parameter and added to the stored origin, the frame
 *   is rebuilt with the up vector D_0022CB88, and func_17EE78 is the sway
 *   update of the same object. The meaning of the vector cleared at 0x10 of
 *   the state is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x17FFF0; one complete USA placement
 */

/* LEVEL_07.REL:0x17FFF0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int path;
    float speed;
    float distance;
    unsigned char pad_0C[0x10];
    unsigned char reverse;
    unsigned char pad_1D[0x27];
    Vec3 sway;
    float field_50;
    int sound_index;
    unsigned int sound_name;
} Parameters;

typedef struct {
    Vec3 target;
    float progress;
    Vec3 color;
    float color_w;
    Vec3 origin;
    float origin_w;
    Vec3 position;
    float angle;
    Vec3 velocity;
    float start_angle;
    Vec3 axis;
    int field_5C;
    int field_60;
    unsigned char point_index;
    int sound;
} State;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
    unsigned char pad_40[5];
    unsigned char mode;
    unsigned char pad_46[0xE];
    Parameters *parameters;
    State *state;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned int color;
} Actor;

extern unsigned int D_0021B094;
extern Vec3 D_0022CB78;
extern Vec3 D_0022CB88;
extern int D_002AD6C0[];

extern void *memset(void *p, int value, unsigned int size);
extern float sqrtf(float x);
extern float sinf(float x);
extern float cosf(float x);
extern float fmodf(float x, float y);
extern float atan2f(float y, float x);
extern void func_17EE78(Actor *actor);
extern int func_12E1C8(unsigned int name, int count);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void SetLength(Vec3 *out, const Vec3 *a, float length)
{
    float scale = length / Sqrt(Dot(a, a));

    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static inline void Normalize(Vec3 *v)
{
    float length_sq = Dot(v, v);
    float inverse;

    if (length_sq < 2.3841857910156e-07f)
        return;
    inverse = 1.0f / Sqrt(length_sq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static inline int Relocate(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021B094 + *slot;
    return 1;
}

int func_17FFF0(Actor *actor)
{
    State *state = actor->state;
    Parameters *p = actor->parameters;
    int mode;

    memset(state, 0, sizeof(State));
    state->point_index = 0;
    Copy(&state->color, &D_0022CB78);
    state->color_w = 0.0f;
    state->origin_w = 0.0f;
    state->angle = state->start_angle = atan2f(actor->position.z, actor->position.x);
    Copy(&state->origin, &actor->position);
    SetLength(&state->velocity, &actor->forward, p->speed * 0.033333335f);
    p->sway.x = p->sway.x * 3.1415927f / 180.0f;
    p->sway.y = p->sway.y * 3.1415927f / 180.0f;
    p->sway.z = p->sway.z * 3.1415927f / 180.0f;
    state->progress = 0.0f;
    Copy(&state->axis, &actor->up);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        Relocate(&p->path);
        mode = actor->mode;
    } while (0);
    if (mode == 3) {
        actor->position.x = p->distance * sinf(state->angle) + state->origin.x;
        actor->position.z = p->distance * cosf(state->angle) + state->origin.z;
        if (p->reverse)
            state->angle -= p->speed * 3.1415927f / 180.0f * 0.033333335f;
        else
            state->angle += p->speed * 3.1415927f / 180.0f * 0.033333335f;
        state->angle = WrapAngle(state->angle);
    } else if (mode == 4) {
        if (p->reverse) {
            Vec3 step;

            state->progress = 1.0f;
            SetLength(&step, &state->velocity, p->distance);
            Add(&state->position, &state->origin, &step);
            SetLength(&actor->forward, &state->velocity, -1.0f);
            Cross(&actor->right, &D_0022CB88, &actor->forward);
            actor->right_w = 0.0f;
            Normalize(&actor->right);
            Cross(&actor->up, &actor->forward, &actor->right);
            actor->up_w = 0.0f;
        }
    }
    Copy(&state->position, &actor->position);
    func_17EE78(actor);
    Add(&state->target, &actor->position, &actor->forward);
    actor->color = 0xFFFFFF;
    if (p->field_50 > 0.0f)
        actor->flags |= 0x40;
    if (p->sound_name != 0)
        state->sound = func_12E1C8(p->sound_name, 9);
    else
        state->sound = D_002AD6C0[p->sound_index];
    return 1;
}
