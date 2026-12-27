/* RAC5 role
 * Symbol: func_156BB8
 * Name: UpdateBlitzGunShot
 * Kind: inferred
 * Subsystem: Weapons / Blitz Gun
 * Confidence: high
 * Behavior: Counts the age of a Blitz Gun shot and removes the shot when the
 *   lifetime of its weapon level is over. On the first step it casts a ray
 *   over the range of the shot, shortens the shot to the hit, spawns five
 *   beams, three flashes and a burst of smoke at the end point, and on the
 *   upgraded weapon starts a lightning bolt. On later steps the upgraded shot
 *   emits more smoke on every second frame, updates the bolt and is removed
 *   when the bolt has finished.
 * Evidence: The class table of the module names this callback
 *   BlitzGunShot::update. func_021640 is the ray test, func_0E9D90 and
 *   func_0EB5D8 create the beams and flashes, func_102D10 emits smoke, and
 *   func_073358 and func_073408 start and update the bolt. All colours,
 *   textures and lifetimes come from tables indexed by the level stored in the
 *   shot.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x157EF0
 */

/* LEVEL_02.REL:0x157EF0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned int u32;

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
    char pad00[0x3F];
    u8 kind;
} ObjectClass;

typedef struct {
    char pad00[0x20];
    char *settings;
    float time;
    char pad28[8];
    signed char state;
    char pad31[8];
} Bolt;

typedef struct {
    Vec3 direction;
    float range;
    Vec4 end;
    int level;
    Bolt bolt;
} Shot;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    ObjectClass *type;
    u8 field_44;
    u8 step;
    char pad46[0x12];
    Shot *shot;
    char pad5C[0x14];
    float time;
} Object;

typedef struct {
    Vec4 point;
    Object *object;
    int kind;
    char pad18[8];
} Hit;

typedef struct {
    char data[0x2C];
} PuffStyle;

typedef struct {
    Vec3 position;
    float radius;
    float scale;
    PuffStyle *style;
} Puff;

typedef struct {
    Vec4 start;
    Vec4 offset;
    Hit hit;
    Puff puff;
} Trace;

typedef union {
    Trace trace;
    Puff puff;
} Work;

typedef struct Beam {
    void (*update)(struct Beam *beam);
    char pad04[2];
    u8 seed;
} Beam;

extern char D_0021C2C8[];
extern const int D_0021C310[2];
extern PuffStyle D_0021C318[2];
extern Vec4 D_0022CDF8;
extern Vec4 D_0022CE08;
extern const u32 D_00232470[2];
extern const u32 D_00232478[2];
extern const u32 D_00232480[2];
extern const u32 D_00232488[2];
extern const int D_00232490[2];
extern const int D_00232498[2][3];
extern const u32 D_002324B0[];

extern int rand(void);
extern int func_021640(float distance, float *output, Hit *hit, const Vec4 *origin, const Vec3 *direction, u32 filter_mask, u32 filter_value, u32 reject_flags);
extern void func_073358(Bolt *bolt, char *settings, Vec4 *start, Vec4 *end, Vec4 *up);
extern void func_073408(Bolt *bolt);
extern void func_082F58(Object *object, int notify);
extern Beam *func_0E9D90(int group, const Vec4 *from, const Vec4 *to, const Vec4 *drift, float width, u32 start_color, u32 end_color, float life, int fade_start, int fade_end, int count, int kind, int flag, int first);
extern void func_0EB5D8(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, u32 color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, u32 tint);
extern void func_102D10(int emitter, Puff *puff, int count, float first, float step);
extern void func_156B58(Beam *beam);
extern unsigned int func_1FFF10(float value);

static inline void Scale(Vec4 *out, const Vec3 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline int RandomInt(int count)
{
    return rand() % count;
}

static inline void Setup(Beam *beam)
{
    if (beam) {
        beam->update = func_156B58;
        beam->seed = RandomInt(255);
    }
}

static inline void AddFlash(int blend, const Vec4 *start, float size, float frames_a, float frames_b, float turn, u32 color, int mode, int texture)
{
    func_0EB5D8(blend, start, &D_0022CDF8, size, 0.0f, frames_a, frames_b, turn, -(0.050000004f * STEP), color, 1.0f, mode, texture, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

static inline int IsFinished(const Bolt *bolt)
{
    return bolt->state == 3;
}

void func_156BB8(Object *object)
{
    Shot *shot = object->shot;
    Work work;
    float time;
    float limit;

    object->time += 1.0f;
    limit = (float)D_002324B0[shot->level];
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
        if (limit <= object->time) {
            func_082F58(object, 1);
            return;
        }
    } while (0);
    time = object->time;
    switch (object->step) {
    case 0: {
        float distance;
        float range;

        Copy4(&work.trace.start, &object->position);
        range = shot->range;
        if (func_021640(range, &distance, &work.trace.hit, &work.trace.start, &shot->direction, 40, 0, 0)) {
            if (work.trace.hit.kind != 2 || (work.trace.hit.object->type->kind != 1 && work.trace.hit.object->type->kind != 5 && work.trace.hit.object->type->kind != 2))
                range = distance * 0.9f;
        }
        Scale(&work.trace.offset, &shot->direction, range);
        Add(&shot->end, &work.trace.start, &work.trace.offset);
        shot->end.w = 1.0f;
        Setup(func_0E9D90(1, &work.trace.start, &shot->end, &D_0022CDF8, 0.8f, D_00232480[shot->level], D_00232480[shot->level], (float)D_002324B0[shot->level], 1, 1, 3, 12, 1, 1));
        Setup(func_0E9D90(0, &work.trace.start, &shot->end, &D_0022CDF8, 0.3f, D_00232470[shot->level], D_00232470[shot->level], (float)D_002324B0[shot->level], 1, 1, 1, 38, 1, 1));
        Setup(func_0E9D90(0, &work.trace.start, &shot->end, &D_0022CDF8, 0.3f, D_00232470[shot->level], D_00232470[shot->level], (float)D_002324B0[shot->level], 1, 1, 1, 12, 1, 1));
        Setup(func_0E9D90(1, &work.trace.start, &shot->end, &D_0022CDF8, 0.3f, D_00232478[shot->level], D_00232478[shot->level], (float)D_002324B0[shot->level], 1, 1, 1, 11, 1, 1));
        Setup(func_0E9D90(1, &work.trace.start, &shot->end, &D_0022CDF8, 0.3f, D_00232478[shot->level] & 0x66FFFFFF, D_00232478[shot->level], (float)D_002324B0[shot->level], 1, 1, 1, D_00232490[shot->level], 1, 1));
        AddFlash(1, &shot->end, 1.3f, (float)(D_002324B0[shot->level] + 3), (float)(D_002324B0[shot->level] - 2), 0.36f, D_00232488[shot->level], 3, D_00232498[shot->level][0]);
        AddFlash(0, &shot->end, 0.5f, (float)(D_002324B0[shot->level] + 3), (float)(D_002324B0[shot->level] - 2), 0.0f, D_00232478[shot->level], 1, D_00232498[shot->level][1]);
        AddFlash(0, &shot->end, 0.8f, (float)(D_002324B0[shot->level] + 3), (float)(D_002324B0[shot->level] - 2), 0.72f, D_00232470[shot->level], 1, D_00232498[shot->level][2]);
        Copy(&work.trace.puff.position, &shot->end);
        work.trace.puff.radius = 0.3f;
        work.trace.puff.scale = 0.5f;
        work.trace.puff.style = &D_0021C318[shot->level];
        func_102D10(D_0021C310[shot->level], &work.trace.puff, 4, 0.0f, 0.0f);
        if (shot->level != 0) {
            func_073358(&shot->bolt, D_0021C2C8, &object->position, &shot->end, &D_0022CE08);
            object->step = 1;
        } else {
            object->step = 2;
        }
        break;
    }
    case 1:
        if ((func_1FFF10(time) & 1) && time < (float)D_002324B0[shot->level] * 0.75f) {
            Copy(&work.puff.position, &shot->end);
            work.puff.radius = 0.3f;
            work.puff.scale = 0.5f;
            work.puff.style = &D_0021C318[shot->level];
            func_102D10(D_0021C310[shot->level], &work.puff, 1, 0.0f, 0.0f);
        }
        if (shot->level != 0) {
            Bolt *bolt = &shot->bolt;

            func_073408(bolt);
            if (IsFinished(bolt))
                func_082F58(object, 1);
        }
        break;
    }
}
