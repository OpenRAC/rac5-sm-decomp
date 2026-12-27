/* RAC5 role
 * Symbol: func_102428
 * Name: UpdateFlyerOnPath
 * Kind: descriptive
 * Subsystem: Level 15 / Flying object
 * Confidence: high
 * Behavior: Moves a flying object along its curved path for one frame. It
 *   advances the time on the path, eases the position toward the point of the
 *   path, points the object along its speed and banks it into the turn. Within
 *   20 units of the landing place it turns the object toward a fixed point and
 *   upright, and when it has arrived and is at rest it puts it on the landing
 *   place and enters state 2.
 * Evidence: The point is start + velocity * t + gravity * t * t / 2 with t
 *   from func_0E83E0. func_0EB9C8 rebuilds the axes from the two directions,
 *   func_0ED388 blends each of them and func_1007F0 gives the direction to
 *   D_002ECBA8. The state callbacks come from the table in D_0016FB00, and
 *   func_0FD140 is queued once near the end. What the object is in the level
 *   is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x103660
 */

/* LEVEL_15.REL:0x103660 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Flyer Flyer;

typedef struct {
    int unk_00;
    void (*step)(Flyer *o);
    void (*enter)(Flyer *o);
    void (*leave)(Flyer *o);
    char pad_10[0xC];
} State;

typedef struct {
    State *states;
    int count;
} StateSet;

typedef struct {
    char pad_00[0x10];
    float speed;
    char pad_14[0x60];
    char preset[4];
} Config;

typedef struct {
    void (*handler)(void);
    float time;
    float delay;
    char pad_0C[0x4C];
} Slot;

typedef struct {
    Slot slots[3];
    unsigned int head;
    unsigned int count;
} Queue;

typedef struct {
    float a;
    float b;
} Cursor;

typedef struct {
    Vec3 forward;
    Vec3 up;
} Axes;

struct Flyer {
    int unk_000;
    int state;
    Vec3 offset;
    float time;
    Vec3 velocity;
    Vec3 gravity;
    float duration;
    Cursor cursor;
    float step;
    Vec3 speed;
    char pad_04C[0x14];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
    char pad_090[0x64];
    Queue queue;
    Vec3 start;
    char pad_210[0x2C];
    Config *config;
};

extern StateSet D_0016FB00;
extern float D_002ECF0C;
extern Vec3 D_002ECBA8;
extern Axes D_002F3D68;

extern float sqrtf(float x);
extern float func_0E83E0(Cursor *cursor, const Vec3 *velocity, const Vec3 *gravity, float speed, float start, float end, float step);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);
extern void func_0ED388(Vec3 *out, const Vec3 *from, const Vec3 *to, float t);
extern char *func_0FCE88(Queue *queue, void (*handler)(void), float delay);
extern void func_0FD100(char *handle, char *preset);
extern void func_0FD140(void *out, void *entry, float weight);
extern void func_1007F0(Vec3 *out, const Flyer *o, const Vec3 *point);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *o, float x, float y, float z)
{
    o->x = x;
    o->y = y;
    o->z = z;
}

static __inline__ void Copy(Vec3 *o, const Vec3 *v)
{
    o->x = v->x;
    o->y = v->y;
    o->z = v->z;
}

static __inline__ void Add(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

static __inline__ void Scale(Vec3 *o, float k, const Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static __inline__ float NormalizeOr(Vec3 *o, const Vec3 *v, const Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;

    if (square < 2.3841858e-07f) {
        Copy(o, fallback);
        return 0.0f;
    }
    length = Sqrt(square);
    Scale(o, 1.0f / length, v);
    return length;
}

static __inline__ void PathPosition(Vec3 *o, const Vec3 *start, const Vec3 *velocity, const Vec3 *gravity, float t)
{
    float half = t * 0.5f * t;

    Set(o, start->x + velocity->x * t + gravity->x * half, start->y + velocity->y * t + gravity->y * half,
        start->z + velocity->z * t + gravity->z * half);
}

static __inline__ void FollowOne(float *value, float *speed, float goal, float rate, float decay)
{
    float offset = *value - goal;
    float pull = (*speed + offset * rate) * decay;
    float next = pull + offset * decay;

    *speed = pull - next * rate;
    *value = next + goal;
}

static __inline__ void Follow(float *value, float *speed, const float *target, float rate, float decay)
{
    int i;

    for (i = 0; i < 3; i++)
        FollowOne(&value[i], &speed[i], target[i], rate, decay);
}

static __inline__ unsigned char IsLast(const Queue *queue, void (*handler)(void))
{
    if (queue->count == 0)
        return 0;
    return queue->slots[(queue->head + queue->count - 1) % 3].handler == handler;
}

static __inline__ void Turn(Vec3 *o, const Vec3 *from, const Vec3 *to, float t)
{
    func_0ED388(o, from, to, t);
}

static __inline__ void Orient(Flyer *o, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&o->right, &o->up, forward, up, &o->right);
    Copy(&o->forward, forward);
}

static __inline__ void SetState(Flyer *o, int state)
{
    State *current = D_0016FB00.states + o->state;

    if (current->leave != 0)
        current->leave(o);
    o->state = state;
    if (D_0016FB00.states[state].enter != 0)
        D_0016FB00.states[state].enter(o);
}

void func_102428(Flyer *o)
{
    Vec3 forward;
    Vec3 up;
    Vec3 target;
    Vec3 path;
    Vec3 other;
    Vec3 before;
    Config *config = o->config;
    float time;
    float last;
    float distance;

    time = func_0E83E0(&o->cursor, &o->velocity, &o->gravity, config->speed, 0.0f, o->duration, o->step);
    if (o->duration < time)
        time = o->duration;
    last = o->time;
    o->time = time;
    PathPosition(&target, &o->start, &o->velocity, &o->gravity, time);
    AddScaled(&path, &o->velocity, &o->gravity, time);
    Follow(&o->pos.x, &o->speed.x, &target.x, (0.16666667f * STEP), D_002ECF0C);
    NormalizeOr(&forward, &path, &o->forward);
    if (time == o->duration) {
        up = o->up;
    } else {
        AddScaled(&other, &path, &o->gravity, last - time);
        NormalizeOr(&before, &other, &forward);
        Sub(&up, &forward, &before);
        Scale(&up, 10.0f, &up);
        up.y += 1.0f;
        NormalizeOr(&up, &up, &o->up);
    }
    Add(&target, &o->start, &o->offset);
    distance = Distance(&target, &o->pos);
    if (distance < 20.0f) {
        Vec3 heading;
        const Axes *world;
        float blend;

        if (!IsLast(&o->queue, func_0FD140))
            func_0FD100(func_0FCE88(&o->queue, func_0FD140, (0.0952381f * 30.0f / 25.0f)), config->preset);
        blend = Sqrt(distance * 0.05f);
        func_1007F0(&heading, o, &D_002ECBA8);
        world = &D_002F3D68;
        Turn(&path, &heading, &forward, blend);
        Turn(&other, &world->up, &up, blend);
    } else {
        path = forward;
        other = up;
    }
    Orient(o, &path, &other);
    if (time == o->duration && distance < 0.1f && Dot(&o->speed, &o->speed) < (1.1111113e-05f * STEP * STEP)) {
        o->pos = target;
        SetState(o, 2);
    }
}
