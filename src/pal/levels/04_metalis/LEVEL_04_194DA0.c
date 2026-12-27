/* RAC5 role
 * Symbol: func_194DA0
 * Name: UpdateCrusher
 * Kind: descriptive
 * Subsystem: Level objects / Crusher
 * Confidence: high
 * Behavior: Runs a crusher on a repeating timetable. It waits,
 *   plays a sound, slides up to two units along its own axis, holds, plays a
 *   second sound and slides back, and refiles its bounds in the collision grid
 *   on every moving frame. When its shapes touch the player on the way it
 *   pulls the player about three tenths of the way to its rest place each frame, and
 *   later marks the player and stops in a fixed state.
 * Evidence: The original class callback table names this slot
 *   Level04Crusher::update; func_195528 returns the time in the cycle,
 *   func_1955D8 tests whether the camera or player crossed its planes,
 *   func_1959F8 tests the contact, and func_098950 and func_098368 remove and
 *   insert the grid node. The meaning of the player flag 0x200000 is not
 *   established.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1961C8
 */

/* LEVEL_04.REL:0x1961C8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[12];
    Vec3 position;
    float w;
} Matrix;

typedef struct {
    char pad_00[0x0C];
    void *collision;
    void *trigger;
    void *sensor;
    char pad_18[0x1C];
} Part;

typedef struct {
    char pad_00[4];
    Part *parts;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Object *owner;
} Link;

typedef struct {
    Matrix rest;
    Matrix inverse;
    Link link;
} Work;

struct Object {
    Matrix matrix;
    Model *model;
    unsigned char part;
    unsigned char state;
    unsigned char contact;
    char pad_47[0x58 - 0x47];
    Work *work;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char bytes[0x68];
} Pool;

extern Sound *D_00221CC4;
extern Sound *D_00221CC8;
extern Pool D_00249EF8[];
extern Matrix D_0024F950;
extern Object *D_0024FEEC[1];

extern void *memset(void *out, int value, unsigned int size);
extern void func_03DFB8(int id);
extern void func_04D8C8(Matrix *player, Matrix *target);
extern void func_083E30(void *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_0851A0(Vec3 *low, Vec3 *high, Object *object);
extern void func_098368(Pool *pool, Link *link, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_098950(Pool *pool, unsigned int handle);
extern void func_131F20(Vec3 *out, const Matrix *matrix, const Vec3 *in);
extern float func_195528(Object *object);
extern int func_1955D8(Object *object);
extern int func_1959F8(Object *object);

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void CopyMatrix(float *d, const float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0) {
        func_083E30(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline unsigned int BuildFlags(Object *object)
{
    Part *part = &object->model->parts[object->part];
    unsigned int keep = object->flags & 0x1420;
    unsigned int plain = keep | 1;
    unsigned int flags = keep | 0x81;

    if (part->collision == 0) {
        flags = plain;
    }
    if (part->trigger != 0) {
        flags |= 0x100;
    }
    if (part->sensor != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if ((object->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static inline int IsWide(const Vec3 *low, const Vec3 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f) {
        return 1;
    }
    return 0;
}

static inline void Release(Pool *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_098950(pool, *handle);
        *handle = 0xFFFF;
    }
}

static inline void Insert(Link *link, int pool, Vec3 *low, Vec3 *high, unsigned int flags)
{
    Release(&D_00249EF8[link->pool], &link->handle);
    link->pool = pool;
    func_098368(&D_00249EF8[pool], link, low, high, flags);
}

static inline void Refile(Link *link, unsigned int flags)
{
    Vec3 low;
    Vec3 high;

    if (func_0851A0(&low, &high, link->owner)) {
        Insert(link, IsWide(&low, &high), &low, &high, flags);
    } else {
        Release(&D_00249EF8[link->pool], &link->handle);
    }
}

static inline void Slide(Object *object, Work *work, Vec3 *move)
{
    func_131F20(move, &work->rest, move);
    Add(&object->matrix.position, &work->rest.position, move);
    Refile(&work->link, BuildFlags(object) | 0x10);
}

void func_194DA0(Object *object)
{
    Work *work = object->work;
    float time = func_195528(object);
    Vec3 move;

    switch (object->state) {
    case 0:
        if (func_1955D8(object)) {
            object->state = 4;
        } else if (time > 4.17499971f) {
            PlaySound(object, D_00221CC8);
            object->state = 1;
        }
        break;
    case 1:
        time = (time - 4.17499971f) / 4.17499971f;
        if (time > 1.0f) {
            time = 1.0f;
            object->state = 2;
        }
        if (object->part == 1) {
            time = -time;
        }
        move = (Vec3){ time * 2.0f };
        Slide(object, work, &move);
        if (func_1959F8(object)) {
            object->contact = 1;
        }
        break;
    case 2:
        if (time > 20.8499985f) {
            PlaySound(object, D_00221CC4);
            object->state = 3;
        }
        break;
    case 3:
        if (object->contact == 1 && time > 33.3499985f) {
            D_0024FEEC[0]->flags |= 0x200000;
            object->contact = 2;
        }
        time = (time - 4.17499971f - 4.17499971f - 12.5f) / 31.25f;
        if (time > 1.0f || time < 0.0f) {
            time = 1.0f;
            if (object->contact == 0) {
                object->state = 0;
            } else {
                object->state = 4;
            }
        }
        time = 1.0f - time;
        if (object->part == 1) {
            time = -time;
        }
        move = (Vec3){ time * 2.0f };
        Slide(object, work, &move);
        break;
    case 4:
        if (object->contact == 0 && time < 4.17499971f) {
            if (!func_1955D8(object)) {
                object->state = 0;
            }
        }
        break;
    }
    if (object->contact == 1) {
        Matrix target;

        CopyMatrix(target.m, D_0024F950.m);
        target.position.x = (work->rest.position.x - target.position.x) * (0.25f * STEP) + target.position.x;
        target.position.y = (work->rest.position.y - target.position.y) * (0.25f * STEP) + target.position.y;
        target.position.z = (work->rest.position.z - target.position.z) * (0.25f * STEP) + target.position.z;
        func_04D8C8(&D_0024F950, &target);
        func_03DFB8(0x31);
    }
}
