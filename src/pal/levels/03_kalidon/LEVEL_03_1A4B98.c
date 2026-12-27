/* RAC5 role
 * Symbol: func_1A4B98
 * Name: SetMungoDroneState
 * Kind: inferred
 * Subsystem: Enemies / Mungo drone
 * Confidence: high
 * Behavior: Puts a drone into a new state and does nothing when it is
 *   already in that state. State 1 places it on the first point of its path,
 *   aligns it with the path direction and scales it by 1.25. State 7 aims at
 *   the player and stores a speed of 2 units toward it. State 9 takes the
 *   drone out of its list, plays a sound and emits a burst of sparks. State 10
 *   remembers the position returned by func_01A0E0. The other states start an
 *   animation with a blend time of 0.125.
 * Evidence: All callers lie between LEVEL_03 0x1A3558 and 0x1A6290, next to
 *   the callbacks of class MungoDrone (update at 0x1A31E0). func_07CB08 starts
 *   an animation, func_0807B0 plays a sound and func_1A53F0 emits the spark
 *   burst. The meaning of the bytes at 0x54 to 0x57 of the drone data is only
 *   partly known: 0x57 is set when the path starts below -90 on the third
 *   axis.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1A60D0
 */

/* LEVEL_03.REL:0x1A60D0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct Link {
    struct Link *next;
    char pad04[0x10];
    struct Link *previous;
} Link;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float nearRange;
    float farRange;
} Sound;

typedef struct {
    char pad00[8];
    float scale;
} Pose;

typedef struct {
    Vec3 velocity;
    char pad0C[0x2C];
    float speed;
    char pad3C[4];
    Path *path;
    char pad44[4];
    float distance;
    float targetX;
    float targetZ;
    unsigned char active;
    unsigned char field55;
    unsigned char field56;
    unsigned char below;
    Vec3 target;
} Data;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
    char pad3C[9];
    unsigned char state;
    char pad46[2];
    Pose *pose;
    char pad4C[8];
    Data *data;
    Link *link;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

extern Sound *D_0022173C;
extern const Vec3 D_00230D88;

extern float sqrtf(float x);
extern void func_01A0B0(Vec4 *out);
extern Vec3 *func_01A0E0(void);
extern void func_07C938(Moby *moby, float start, unsigned int animation);
extern void func_07CB08(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_0807B0(Moby *moby, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float nearRange, float farRange);
extern void func_1A5298(Moby *moby);
extern void func_1A53F0(Moby *moby);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return;
    }
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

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

static inline void Unlink(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

static inline void PlaySound(Moby *moby, Sound **stored)
{
    Sound *sound = *stored;

    if (sound != 0) {
        func_0807B0(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->nearRange, sound->farRange);
    }
}

void func_1A4B98(Moby *moby, unsigned char state)
{
    Data *data;

    if (moby->state == state) {
        return;
    }
    data = moby->data;
    switch (state) {
    case 1: {
        Path *path = data->path;

        Copy(&moby->position, (Vec3 *)&path->points[0]);
        Sub(&moby->forward, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
        Normalize(&moby->forward);
        Cross(&moby->right, &D_00230D88, &moby->forward);
        Cross(&moby->up, &moby->forward, &moby->right);
        SetLength(&moby->right, 1.25f);
        SetLength(&moby->up, 1.25f);
        SetLength(&moby->forward, 1.25f);
        data->active = 1;
        if (moby->position.z > -90.0f) {
            data->below = 0;
        } else {
            data->below = 1;
        }
        func_07C938(moby, 0.0f, 11);
        moby->flags &= ~0x20;
        break;
    }
    case 2:
        func_07CB08(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 3:
        func_1A5298(moby);
        func_07CB08(moby, 11, 0.125f, 0, 1, 0.0f);
        break;
    case 4:
        moby->timer = 0.0f;
        func_07CB08(moby, 1, 0.125f, 0, 1, moby->timer);
        break;
    case 5:
        data->speed = (4.0f * STEP);
        func_07CB08(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 6:
        func_07CB08(moby, 0, 0.125f, 0, 1, 0.0f);
        break;
    case 7: {
        Vec4 target;
        Vec3 delta;

        func_01A0B0(&target);
        Sub(&delta, (Vec3 *)&target, &moby->position);
        data->distance = delta.x * delta.x + delta.z * delta.z;
        data->targetX = target.x;
        data->targetZ = target.z;
        Normalize(&delta);
        Scale(&data->velocity, &delta, 2.0f);
        break;
    }
    case 8:
        func_07CB08(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    case 9:
        Unlink(moby->link);
        moby->timer = 0.0f;
        PlaySound(moby, &D_0022173C);
        func_1A53F0(moby);
        break;
    case 10:
        func_07CB08(moby, 8, 0.125f, 0, 1, 0.0f);
        data->field55 = 0;
        data->field56 = 0;
        moby->pose->scale = 1.5f;
        Copy(&data->target, func_01A0E0());
        break;
    case 11:
        func_07CB08(moby, 9, 0.125f, 0, 1, 0.0f);
        break;
    }
    moby->state = state;
}
