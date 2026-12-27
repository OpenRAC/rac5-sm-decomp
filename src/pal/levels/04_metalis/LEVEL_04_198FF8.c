/* RAC5 role
 * Symbol: func_198FF8
 * Name: MicroBotSurvival_Update
 * Kind: descriptive
 * Subsystem: Metalis / Micro bot survival
 * Confidence: high
 * Behavior: Update callback of the micro bot survival mode. State 1 opens
 *   the area with func_199A08, creates the cursor particle and saves the
 *   camera matrix. State 7 counts the robots at the ports to detect the end,
 *   spawns a robot after each delay with func_1C30D8, locks the cursor on the
 *   robot under it or moves it with the stick, switches to the next robot in
 *   the pressed direction with func_19A360, passes the selected color to the
 *   chosen robot with func_1C33E0 and keeps the cursor inside the bounds of
 *   the area. State 6 closes the area and removes the particles, and state 2
 *   returns the control to the hero.
 * Evidence: The class callback table names this address
 *   MicroBotSurvival::update. The accepted function at LEVEL_04:0x199A08 is
 *   named SwitchSurvivalArea and fills the same state record with the bot
 *   ports, the spawner, the delay and the bot count. func_19A360 is the
 *   accepted FindNearestActorInFront. What states 3, 4 and 5 stand for is
 *   taken only from the counts that lead to 3 and 4.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x19A430
 */

/* LEVEL_04.REL:0x19A430 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Object Object;

typedef struct {
    char pad_00[0x1C];
    Object *owner;
} Motion;

typedef struct {
    char pad_00[4];
    unsigned char visible;
    char pad_05[7];
    Vec3 position;
    char pad_18[0xC];
    Motion motion;
} Particle;

typedef struct {
    Matrix *frame;
    unsigned char robots;
} Links;

typedef struct {
    Particle *cursor;
    Particle *marker;
    Object *ports[3];
    Vec3 low;
    Object *target;
    Vec3 high;
    Object *spawner;
    Vec3 offset;
    float delay;
    unsigned int ticks;
    unsigned int port_count;
    unsigned char total;
    unsigned char spawned;
    unsigned char lost;
    unsigned char active;
} Survival;

struct Object {
    Matrix matrix;
    char pad_40[5];
    unsigned char state;
    char pad_46[0xE];
    Links *links;
    Survival *data;
    char pad_5C[0x14];
    float time;
};

struct ActiveParticle {
    Particle *record;
};

typedef struct GDE_Sound GDE_Sound;
typedef struct SND_Positional SND_Positional;

struct CursorSound {
    GDE_Sound *sound;
};

extern unsigned char D_0020858E;
extern unsigned int D_0020D138;
extern struct ActiveParticle D_0020F858;
extern struct CursorSound D_00221E24;
extern Vec3 D_002317F8;
extern int D_00234170;
extern int D_0023D378[];
extern Matrix D_0024A3F8;
extern char D_0024F950[];
extern Matrix D_003B1480;

extern float fabsf(float x);
extern int SND_Play__FP9GDE_SoundffPP14SND_PositionalUi(GDE_Sound *sound, float volume, float pitch, SND_Positional **handle, unsigned int flags);
extern float func_014628(Vec3 *stick, unsigned short pad);
extern int func_03A080(char *hero);
extern void func_03DAC0(int enabled);
extern void func_08B080(unsigned int mask);
extern char *func_08B148(int mask);
extern unsigned int func_08B4F0(int buttons);
extern unsigned int func_08B528(int buttons);
extern void func_09A948(Particle *particle);
extern void func_0BC710(int value);
extern void func_0C0FE8(int enabled);
extern void func_0D01D0(int menu);
extern void func_0D0240(unsigned int slot);
extern int func_0D0280(unsigned int slot);
extern Particle *func_0ECE58(int kind, const Vec3 *position, unsigned int color, float size, float life, float fade_time, float angle, float growth, Object *owner, int mode, int index, float delay, float radius);
extern void func_199A08(Object *object, int enabled);
extern void func_19A028(Object *object);
extern void func_19A048(Object *object);
extern Object *func_19A268(Vec3 *position);
extern Object *func_19A360(const Vec3 *origin, const Vec4 *direction, const Object *ignored);
extern Object *func_1C30D8(Object *owner, Vec4 *position, Vec4 *direction);
extern void func_1C33E0(Object *object, int color, int force);
extern int func_1C5E78(const Object *object);
extern void func_1C6D28(Object *spawner);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Add(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddOffset(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Negate(Vec4 *out, const Vec4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void CopyAxis(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : (*high < *value ? high : value);
}

static __inline__ void ClampVector(Vec3 *out, const Vec3 *value, const Vec3 *low, const Vec3 *high)
{
    out->x = *Clamp(&value->x, &low->x, &high->x);
    out->y = *Clamp(&value->y, &low->y, &high->y);
    out->z = *Clamp(&value->z, &low->z, &high->z);
}

static __inline__ unsigned char IsNear(float a, float b, float tolerance)
{
    if (!(fabsf(a - b) <= tolerance))
        return 0;
    return 1;
}

static __inline__ void Release(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_0020F858.record)
            D_0020F858.record = 0;
        else
            func_09A948(particle);
    }
}

#define RELEASE(particle) \
    do { \
        if ((particle) != 0) { \
            Release(particle); \
            (particle) = 0; \
        } \
    } while (0)

static __inline__ void PlaySound(GDE_Sound *sound)
{
    if (sound)
        SND_Play__FP9GDE_SoundffPP14SND_PositionalUi(sound, 1.0f, 1.0f, 0, D_0020D138);
}

static __inline__ unsigned char IsHeroKind(void)
{
    return func_03A080(D_0024F950);
}

static __inline__ Particle *CreateCursor(const Matrix *frame)
{
    Vec3 position;

    Add(&position, &frame->position, &frame->forward);
    return func_0ECE58(0, &position, 0x66FFFFFF, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 3, 56, 0.0f, 3.0f);
}

static __inline__ int CountRobots(const Survival *data)
{
    unsigned int i;
    int robots = 0;

    for (i = 0; i < data->port_count; i++) {
        if (data->ports[i])
            robots += data->ports[i]->links->robots;
    }
    return robots;
}

static __inline__ Object *SpawnRobot(Object *object, const Survival *data)
{
    Vec4 position;

    Copy4(&position, &data->spawner->matrix.position);
    position.y += 0.2f;
    return func_1C30D8(object, &position, &data->spawner->matrix.forward);
}

/* Keeps the marker and the cursor on the chosen robot. */
#define FOLLOW_ROBOT(data, robot) \
    { \
        if ((data)->marker == 0) { \
            (data)->marker = func_0ECE58(0, 0, 0xFF22FF22, 0.6f, 0.0f, 0.0f, 0.0f, 0.0f, robot, 3, 56, 0.0f, 3.0f); \
            Copy(&(data)->offset, &D_002317F8); \
            (data)->cursor->visible = 1; \
        } else { \
            Motion *motion = &(data)->marker->motion; \
            if (motion->owner != (robot)) { \
                motion->owner = (robot); \
                Copy(&(data)->offset, &D_002317F8); \
            } \
        } \
        AddOffset(&(data)->cursor->position, &(robot)->matrix.position, &(data)->offset); \
    }

static __inline__ void SetCamera(const Matrix *view)
{
    D_0024A3F8 = *view;
    D_0020858E = 1;
}

void func_198FF8(Object *object)
{
    Links *links = object->links;
    Survival *data = object->data;

    switch (object->state) {
    case 1:
        data->spawned = 0;
        data->lost = 0;
        data->delay = 0.0f;
        data->total = 0;
        data->port_count = 0;
        func_199A08(object, 1);
        data->active = 1;
        object->time = data->delay > (45.000896f / STEP) ? data->delay - (45.000896f / STEP) : (45.000896f / STEP);
        func_03DAC0(0);
        data->cursor = CreateCursor(links->frame);
        func_19A048(object);
        SetCamera(&D_003B1480);
        object->state = 7;
        break;
    case 7: {
        int robots;
        int color;

        if (!data->active)
            object->state = 6;
        robots = CountRobots(data);
        if (robots == 0)
            object->state = 3;
        else if (data->lost == data->total)
            object->state = 4;
        func_08B080(0x100);
        func_0BC710(2);
        if (object->time > data->delay && data->spawned < data->total) {
            if (SpawnRobot(object, data)) {
                func_1C6D28(data->spawner);
                data->spawned++;
            }
            object->time = 0.0f;
        } else {
            object->time += 1.0f;
        }
        if (data->cursor) {
            Object *robot = func_19A268(&data->cursor->position);

            if (robot && func_1C5E78(robot)) {
                if (data->target != robot) {
                    data->target = robot;
                    PlaySound(D_00221E24.sound);
                }
                FOLLOW_ROBOT(data, robot);
            } else if (data->marker) {
                Release(data->marker);
                data->marker = 0;
                data->target = 0;
                data->cursor->visible = 0;
            }
        }
        func_0D01D0(2);
        func_0C0FE8(1);
        color = func_0D0280(2);
        if (color != -1) {
            func_0D0240(2);
            if (data->target)
                func_1C33E0(data->target, (unsigned char)D_0023D378[color], 0);
        }
        {
            Vec3 stick;
            float amount = func_014628(&stick, 0x100);

            if (IsNear(amount, 1.0f, 0.1f) && data->cursor) {
                stick.x = -stick.x;
                Scale(&stick, amount * 0.5f);
                if (data->target) {
                    data->offset.y += stick.z;
                    if (D_00234170 == 24)
                        data->offset.x -= stick.x;
                    else
                        data->offset.z += stick.x;
                } else {
                    data->cursor->position.y += stick.z;
                    if (D_00234170 == 24)
                        data->cursor->position.x -= stick.x;
                    else
                        data->cursor->position.z += stick.x;
                }
            }
        }
        data->ticks++;
        if (data->ticks >= 6) {
            Object *found = 0;
            int buttons = *(int *)(func_08B148(0x100) + 4);
            Vec4 direction;

            if (buttons & 0x10) {
                found = func_19A360(&data->cursor->position, &links->frame->up, data->target);
            } else if (buttons & 0x40) {
                Negate(&direction, &links->frame->up);
                found = func_19A360(&data->cursor->position, &direction, data->target);
            } else if (func_08B4F0(buttons)) {
                Negate(&direction, &links->frame->right);
                found = func_19A360(&data->cursor->position, &direction, data->target);
            } else if (func_08B528(buttons)) {
                CopyAxis(&direction, &links->frame->right);
                found = func_19A360(&data->cursor->position, &direction, data->target);
            }
            if (found) {
                data->target = found;
                data->ticks = 0;
                PlaySound(D_00221E24.sound);
                FOLLOW_ROBOT(data, data->target);
            }
        }
        ClampVector(&data->cursor->position, &data->cursor->position, &data->low, &data->high);
        break;
    }
    case 6:
        func_19A028(object);
        RELEASE(data->cursor);
        RELEASE(data->marker);
        data->target = 0;
        func_08B080(2);
        func_03DAC0(1);
        object->state = 2;
        break;
    case 2:
        object->state = 0;
        D_0020858E = 0;
        if (IsHeroKind())
            func_0D01D0(-1);
        else
            func_0D01D0(0);
        break;
    case 3:
    case 4:
    case 5:
        break;
    }
}
