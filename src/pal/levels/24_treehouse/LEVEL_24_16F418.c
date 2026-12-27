/* RAC5 role
 * Symbol: func_16F418
 * Name: MicroBotSurvival_Update
 * Kind: descriptive
 * Subsystem: Metalis / Micro bot survival
 * Confidence: high
 * Behavior: Update callback of the micro bot survival mode. State 1 opens
 *   the area with func_16FE28, creates the cursor particle and saves the
 *   camera matrix. State 7 counts the robots at the ports to detect the end,
 *   spawns a robot after each delay with func_191D00, locks the cursor on the
 *   robot under it or moves it with the stick, switches to the next robot in
 *   the pressed direction with func_170780, passes the selected color to the
 *   chosen robot with func_192008 and keeps the cursor inside the bounds of
 *   the area. State 6 closes the area and removes the particles, and state 2
 *   returns the control to the hero.
 * Evidence: The class callback table names this address
 *   MicroBotSurvival::update. The accepted function at LEVEL_04:0x199A08 is
 *   named SwitchSurvivalArea and fills the same state record with the bot
 *   ports, the spawner, the delay and the bot count. func_170780 is the
 *   accepted FindNearestActorInFront. What states 3, 4 and 5 stand for is
 *   taken only from the counts that lead to 3 and 4.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x170800
 */

/* LEVEL_24.REL:0x170800 */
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

extern unsigned char D_001C008E;
extern unsigned int D_001C4C38;
extern struct ActiveParticle D_001C7018;
extern struct CursorSound D_001D96CC;
extern Vec3 D_001E8BF8;
extern int D_001EB570;
extern int D_001F1818[];
extern Matrix D_001FBAF8;
extern char D_00201040[];
extern Matrix D_00360BD8;

extern float fabsf(float x);
extern int SND_Play__FP9GDE_SoundffPP14SND_PositionalUi(GDE_Sound *sound, float volume, float pitch, SND_Positional **handle, unsigned int flags);
extern float func_013908(Vec3 *stick, unsigned short pad);
extern int func_031B30(char *hero);
extern void func_035148(int enabled);
extern void func_081088(unsigned int mask);
extern char *func_081150(int mask);
extern unsigned int func_0814F8(int buttons);
extern unsigned int func_081530(int buttons);
extern void func_090798(Particle *particle);
extern void func_0B0798(int value);
extern void func_0B5098(int enabled);
extern void func_0C4280(int menu);
extern void func_0C42F0(unsigned int slot);
extern int func_0C4330(unsigned int slot);
extern Particle *func_0DE8E8(int kind, const Vec3 *position, unsigned int color, float size, float life, float fade_time, float angle, float growth, Object *owner, int mode, int index, float delay, float radius);
extern void func_16FE28(Object *object, int enabled);
extern void func_170448(Object *object);
extern void func_170468(Object *object);
extern Object *func_170688(Vec3 *position);
extern Object *func_170780(const Vec3 *origin, const Vec4 *direction, const Object *ignored);
extern Object *func_191D00(Object *owner, Vec4 *position, Vec4 *direction);
extern void func_192008(Object *object, int color, int force);
extern int func_194AA0(const Object *object);
extern void func_195950(Object *spawner);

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
        if (particle == D_001C7018.record)
            D_001C7018.record = 0;
        else
            func_090798(particle);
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
        SND_Play__FP9GDE_SoundffPP14SND_PositionalUi(sound, 1.0f, 1.0f, 0, D_001C4C38);
}

static __inline__ unsigned char IsHeroKind(void)
{
    return func_031B30(D_00201040);
}

static __inline__ Particle *CreateCursor(const Matrix *frame)
{
    Vec3 position;

    Add(&position, &frame->position, &frame->forward);
    return func_0DE8E8(0, &position, 0x66FFFFFF, 0.9f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 3, 56, 0.0f, 3.0f);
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
    return func_191D00(object, &position, &data->spawner->matrix.forward);
}

/* Keeps the marker and the cursor on the chosen robot. */
#define FOLLOW_ROBOT(data, robot) \
    { \
        if ((data)->marker == 0) { \
            (data)->marker = func_0DE8E8(0, 0, 0xFF22FF22, 0.6f, 0.0f, 0.0f, 0.0f, 0.0f, robot, 3, 56, 0.0f, 3.0f); \
            Copy(&(data)->offset, &D_001E8BF8); \
            (data)->cursor->visible = 1; \
        } else { \
            Motion *motion = &(data)->marker->motion; \
            if (motion->owner != (robot)) { \
                motion->owner = (robot); \
                Copy(&(data)->offset, &D_001E8BF8); \
            } \
        } \
        AddOffset(&(data)->cursor->position, &(robot)->matrix.position, &(data)->offset); \
    }

static __inline__ void SetCamera(const Matrix *view)
{
    D_001FBAF8 = *view;
    D_001C008E = 1;
}

void func_16F418(Object *object)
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
        func_16FE28(object, 1);
        data->active = 1;
        object->time = data->delay > (45.000896f / STEP) ? data->delay - (45.000896f / STEP) : (45.000896f / STEP);
        func_035148(0);
        data->cursor = CreateCursor(links->frame);
        func_170468(object);
        SetCamera(&D_00360BD8);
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
        func_081088(0x100);
        func_0B0798(2);
        if (object->time > data->delay && data->spawned < data->total) {
            if (SpawnRobot(object, data)) {
                func_195950(data->spawner);
                data->spawned++;
            }
            object->time = 0.0f;
        } else {
            object->time += 1.0f;
        }
        if (data->cursor) {
            Object *robot = func_170688(&data->cursor->position);

            if (robot && func_194AA0(robot)) {
                if (data->target != robot) {
                    data->target = robot;
                    PlaySound(D_001D96CC.sound);
                }
                FOLLOW_ROBOT(data, robot);
            } else if (data->marker) {
                Release(data->marker);
                data->marker = 0;
                data->target = 0;
                data->cursor->visible = 0;
            }
        }
        func_0C4280(2);
        func_0B5098(1);
        color = func_0C4330(2);
        if (color != -1) {
            func_0C42F0(2);
            if (data->target)
                func_192008(data->target, (unsigned char)D_001F1818[color], 0);
        }
        {
            Vec3 stick;
            float amount = func_013908(&stick, 0x100);

            if (IsNear(amount, 1.0f, 0.1f) && data->cursor) {
                stick.x = -stick.x;
                Scale(&stick, amount * 0.5f);
                if (data->target) {
                    data->offset.y += stick.z;
                    if (D_001EB570 == 24)
                        data->offset.x -= stick.x;
                    else
                        data->offset.z += stick.x;
                } else {
                    data->cursor->position.y += stick.z;
                    if (D_001EB570 == 24)
                        data->cursor->position.x -= stick.x;
                    else
                        data->cursor->position.z += stick.x;
                }
            }
        }
        data->ticks++;
        if (data->ticks >= 6) {
            Object *found = 0;
            int buttons = *(int *)(func_081150(0x100) + 4);
            Vec4 direction;

            if (buttons & 0x10) {
                found = func_170780(&data->cursor->position, &links->frame->up, data->target);
            } else if (buttons & 0x40) {
                Negate(&direction, &links->frame->up);
                found = func_170780(&data->cursor->position, &direction, data->target);
            } else if (func_0814F8(buttons)) {
                Negate(&direction, &links->frame->right);
                found = func_170780(&data->cursor->position, &direction, data->target);
            } else if (func_081530(buttons)) {
                CopyAxis(&direction, &links->frame->right);
                found = func_170780(&data->cursor->position, &direction, data->target);
            }
            if (found) {
                data->target = found;
                data->ticks = 0;
                PlaySound(D_001D96CC.sound);
                FOLLOW_ROBOT(data, data->target);
            }
        }
        ClampVector(&data->cursor->position, &data->cursor->position, &data->low, &data->high);
        break;
    }
    case 6:
        func_170448(object);
        RELEASE(data->cursor);
        RELEASE(data->marker);
        data->target = 0;
        func_081088(2);
        func_035148(1);
        object->state = 2;
        break;
    case 2:
        object->state = 0;
        D_001C008E = 0;
        if (IsHeroKind())
            func_0C4280(-1);
        else
            func_0C4280(0);
        break;
    case 3:
    case 4:
    case 5:
        break;
    }
}
