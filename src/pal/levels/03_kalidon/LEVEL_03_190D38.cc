/* RAC5 role
 * Symbol: func_190D38
 * Name: UpdateSinkingPlatform
 * Kind: descriptive
 * Subsystem: Kalidon / Platform sequence
 * Confidence: high
 * Behavior: Runs the ten stages of the large sinking platform. The platform
 *   waits until the player enters its start area, sinks in steps and stops for
 *   each group of guards and for two waves, then drops down the shaft with
 *   sparks and an alarm, crashes with a shaking camera, waits for the player
 *   at the exit area, plays a scene in which the cage rises, and finally moves
 *   the pieces of the climb with the player and opens the exit. While it sinks
 *   it aims the stage camera; when its height changed it registers the
 *   platform again.
 * Evidence: The class table names this body Lvl3Platform::update.
 *   func_193860 and func_1938A8 give the number and the entries of a guard
 *   group, func_084588 tests the areas, func_1ABCF0 starts a guard and
 *   func_193F38 is called at the end of every update. The exact role of the
 *   single crew members is inferred from their model hashes. The scoped object
 *   without data in the source stands for 4 bytes of the retail frame that no
 *   retail instruction touches.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x192218
 */

/* LEVEL_03.REL:0x192218 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

#define EASE(a, b, t) \
    ((t) <= 0.0001f   ? (a) \
     : (t) >= 0.999f ? (b) \
                     : ((b) - (a)) * ((t) * (t) * -2.0f * (t) + (t) * (t) * 3.0f) + (a))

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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

struct Object;

typedef struct {
    char pad00[0x28];
    void (*moved)(Object *object);
} Methods;

typedef struct {
    char pad00[0xC];
    void *exclude;
    int option10;
    void *shape;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    void *shape;
    char pad0C[4];
    Methods *methods;
    char pad14[0x10];
    unsigned int hash;
    char pad28[0x17];
    unsigned char kind;
} Model;

typedef struct Node {
    struct Node *next;
    char pad04[0xB];
    unsigned char pool;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Panel;

typedef struct {
    char pad00[0x25];
    unsigned char blocked;
} GateSetup;

typedef struct TriggerVolume TriggerVolume;

typedef struct {
    Panel *panel;
    Object *lower;
    Object *upper;
    const TriggerVolume *start_area;
    const TriggerVolume *exit_area;
    const TriggerVolume *shaft_area;
    void *hum;
    float spark_x[4];
    float spark_z[4];
    Object *anchor;
    Object *landing;
    unsigned char ring_count;
    unsigned char rising;
    char pad46[2];
    float speed;
    unsigned char stage;
    unsigned char guard;
    unsigned char wave;
    unsigned char slot;
    char pad50[0x3C];
    float trail[8];
    float ring_x[8];
    float ring_z[8];
    Object *crew[20];
    Object *gate;
    char pad140[4];
    float target_height;
    float ground;
    Object *exit;
    float exit_height;
    void *alarm;
} Setup;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char part;
    unsigned char mode;
    unsigned char count;
    char pad47[0xD];
    union {
        Setup *setup;
        GateSetup *gate_setup;
    };
    Node *node;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad040[0xC0];
    short action;
    char pad102[0x66];
    int grounded;
    char pad16C[0x94];
    Vec4 heading;
    Vec4 facing;
    char pad220[0x88];
    Vec3 look;
    char pad2B4[0x2C];
    float floor;
    char pad2E4[0x50];
    Object *support;
    char pad338[4];
    float ground;
    char pad340[0x270];
    Matrix *body;
    char pad5B4[0x3AC];
    unsigned long long low_flags : 32;
    unsigned long long flag32 : 1;
    unsigned long long flags33 : 12;
    unsigned long long flag45 : 1;
    unsigned long long flags46 : 17;
    unsigned long long flag63 : 1;
    char pad968[0x140];
    float fall_speed;
    char padAAC[0x504];
    float eye_height;
} Player;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_range;
    float far_range;
} Sound;

typedef struct {
    char pad00[0x10];
    unsigned int color;
    unsigned int fade;
    float speed_low;
    float speed_high;
    float length;
    float width;
    float thin;
    float life_low;
    float life_high;
    char pad34[6];
    unsigned char group;
} Trail;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[2];
    unsigned char kind;
    char pad03;
    Object *object;
} Entry;

typedef struct {
    unsigned short flags;
    unsigned short material;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    void *face;
    int kind;
} Contact;

typedef struct Burst Burst;

extern "C" {
extern float D_0020791C;
extern float D_0022138C;
extern float D_00221390;
extern float D_00221394;
extern unsigned char D_00221398;
extern Matrix D_002213A0;
extern Matrix D_002213E0;
extern unsigned char D_00221424;
extern Sound *D_00221428;
extern Sound *D_0022142C;
extern Sound *D_00221430;
extern Sound *D_00221434;
extern char D_00228130[];
extern Matrix D_00230CC0;
extern Vec3 D_00230D88;
extern Vec3 D_00230D98;
extern const float D_0023DC88[];
extern const float D_0023DC98[];
extern Vec3 D_0023DCA0;
extern Vec2 D_0023DCB0;
extern Trail D_0023DCB8;
extern char D_0023DCF8[];
extern char D_0023DD10[];
extern const int D_0023DD28[];
extern const int D_0023DD38[];
extern Pool D_0024A578[];
extern Entry **D_0024A648;
extern Player D_0024FFC0;
extern char D_003B1C20[];
extern Burst D_003B1CC0;
extern Matrix D_003B1D10;
extern char D_003B1D50[];
extern Matrix D_003B1DC0;
extern char D_00001398[];
extern char D_00003030[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern void func_001088(int slot, char *update, Matrix *record);
extern Matrix *func_001160(int slot);
extern Matrix *func_001200(void);
extern void func_001768(int slot, char *first, Matrix *second, Matrix *from, char *record, float scale);
extern void func_0033D0(int value);
extern Matrix *func_003478(void);
extern float *func_003488(void);
extern void func_003720(int time, int slot, float x, float y);
extern void func_003780(int time, float x, float y, int slot);
extern void func_003870(float x, int time, float y, int slot);
extern void func_0038F0(Vec4 *direction, int time, int kind, float scale);
extern void func_0039A8(int time, float value, int slot);
extern void func_0039D0(int time, float value, int slot);
extern void func_003A00(int time, float value, int slot);
extern void func_003A28(int time, float value, int slot);
extern void func_003BD8(int value);
extern void func_018EA0(Matrix *place, unsigned char flag, int save);
extern void func_027360(int index, unsigned char set, unsigned char clear);
extern void func_03A3C0(void *object);
extern int func_03A600(Player *player);
extern void func_03A858(int kind);
extern void func_04A430(Player *player);
extern int func_069508(Player *player);
extern void func_070FA8(void *place, char *a, char *b);
extern void func_0807B0(Object *object, Sound *sound, void **voice, int loop, int fade, int option, unsigned char priority, int start,
                        float volume, float pitch, float near_range, float far_range);
extern void func_080918(void *voice);
extern int func_081B70(Vec4 *low, Vec4 *high, Object *object);
extern int func_084588(const TriggerVolume *volume, const Vec3 *point);
extern void func_087C40(unsigned int value);
extern int func_087DE0(int index);
extern void func_0951A0(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_0956D0(Entry **list, Pool *pool, Vec3 *low, Vec3 *high, int mask, int value);
extern void func_0B5290(void *a, char *text, void *c, void *d);
extern void func_0DB010(int kind, const Vec3 *position, const Vec3 *direction, float weight, float size, unsigned int color,
                        unsigned int fade, float grow, float drift, float spin, void *matrix, int mode, int tag);
extern void func_0DBF08(float strength, float amount, float time, int kind, float *position, unsigned int color, int mode, int index,
                        int mask, unsigned int flags);
extern void func_0DC028(int group, const Vec3 *position, const Vec3 *direction, float speed, float length, float width,
                        unsigned int color, unsigned int fade, float thin, float life, int mode, float scale, int style, int context);
extern void func_0DFE18(const Vec3 *position, const Vec3 *direction, const Burst *burst, float *trail);
extern unsigned char func_1110C8(float *distance, Vec3 *point, Vec3 *normal, Surface *surface, Vec3 *center, void *shape, Object *object,
                                 unsigned int excluded, float radius);
extern char *func_130878(int key);
extern void func_18D038(Object *object, Vec3 *out);
extern void func_18D0A8(Object *object);
extern void func_18D118(Object *object);
extern int func_193860(Object *object, unsigned int stage);
extern Object *func_1938A8(Object *object, unsigned int stage, int index);
extern Object *func_193920(const Object *object, int wave, unsigned int slot);
extern void func_193F38(Object *object);
extern void func_194860(Vec3 *position);
extern void func_197298(Object *object);
extern void func_197308(Object *object);
extern void func_1ABCF0(Object *object, float *height, Vec2 *point, Object *platform);
extern Object *func_1BFB10(char *shape, char *body, int entry, Object *object, Vec3 *direction);
extern void func_190D38(Object *object, float step);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline void Set4(Vec4 *out, const float &x, const float &y, const float &z, const float &w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static inline void CopyMatrix(Matrix *out, const Matrix *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Abs(float x)
{
    return __builtin_fabsf(x);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static inline void NormalizeOr(Vec3 *v, const Vec3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f) {
        Copy(v, fallback);
    } else {
        float scale;

        scale = 1.0f / Sqrt(square);
        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

static inline float Settle(float current, float next, float limit)
{
    if (Abs(current - next) > limit)
        return current;
    return next;
}

static inline float RandUnit()
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandAngle()
{
    return 2.0f * RandUnit() * 3.1415927f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandUnit();
}

static inline int RandomIndex(int count)
{
    return rand() % count;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Accumulate(Vec3 *v, const Vec3 *amount)
{
    v->x += amount->x;
    v->y += amount->y;
    v->z += amount->z;
}

static inline void ScaleFlat(Vec3 *v, float s)
{
    v->x *= s;
    v->z *= s;
}

static inline void MoveFlat(Vec3 *v, const Vec3 *amount)
{
    v->x += amount->x;
    v->z += amount->z;
}

static inline void Flatten(Vec2 *out, const Vec3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static inline void Circle(Vec2 *v, float angle)
{
    v->x = cosf(angle);
    v->z = sinf(angle);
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

static inline const int &Min(const int &a, const int &b)
{
    return a < b ? a : b;
}

static inline Matrix *GetView()
{
    if (func_001200() != 0)
        return func_001200();
    return &D_00230CC0;
}

static inline Player *GetPlayer()
{
    return &D_0024FFC0;
}

static inline void Face(Matrix *m, const Vec3 *from, const Vec3 *to, const Vec3 *up)
{
    Subtract((Vec3 *)&m->forward, to, from);
    Normalize((Vec3 *)&m->forward);
    m->forward.w = 0.0f;
    Cross((Vec3 *)&m->right, up, (Vec3 *)&m->forward);
    m->right.w = 0.0f;
    Normalize((Vec3 *)&m->right);
    Cross((Vec3 *)&m->up, (Vec3 *)&m->forward, (Vec3 *)&m->right);
    m->up.w = 0.0f;
}

static inline void GetCameraPlace(Vec3 *out)
{
    const Vec4 *position = &GetPlayer()->position;

    out->x = D_0023DCB0.x;
    out->z = D_0023DCB0.z;
    out->y = position->y + D_00221390;
}

static inline void GetCameraTarget(Vec4 *out)
{
    Player *player = GetPlayer();

    Copy4(out, &player->position);
    out->y += player->eye_height;
}

static inline void AimCamera(const Vec4 *from, const Vec4 *to)
{
    Copy((Vec3 *)&D_003B1D10.position, (Vec3 *)from);
    Face(&D_003B1D10, (Vec3 *)from, (Vec3 *)to, &D_00230D88);
    D_003B1D10.right.w = 0.0f;
    D_003B1D10.up.w = 0.0f;
    D_003B1D10.forward.w = 0.0f;
    D_003B1D10.position.w = 1.0f;
}

static inline void LookDown(Matrix *m)
{
    Set4(&m->forward, 0.0f, -1.0f, 0.0f, 0.0f);
    Set4(&m->up, 0.0f, 0.0f, 1.0f, 0.0f);
    Set4(&m->right, 1.0f, 0.0f, 0.0f, 0.0f);
    Set4(&m->position, 46.724f, -85.0f, -10.0f, 1.0f);
}

static inline void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_0807B0(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_range, sound->far_range);
}

static inline void StopSound(void **voice)
{
    if (*voice != 0) {
        func_080918(*voice);
        *voice = 0;
    }
}

static inline void Shake(float strength, float amount, float time)
{
    func_0DBF08(strength, amount, time, 0, 0, 0xFFFFFFFF, 0, 7, 0, 0xFFFFFFFF);
}

static inline void Notify(Object *object)
{
    if (object->model->methods->moved != 0)
        object->model->methods->moved(object);
}

static inline void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int pool)
{
    Unlink(node);
    node->pool = pool;
    func_0951A0(&D_0024A578[pool], node, low, high, flags);
}

static inline void Refresh(Object *object, Node *node)
{
    Vec4 low;
    Vec4 high;
    Part *part = &object->model->parts[object->part];
    unsigned int flags = (object->flags & 0x1420) | 1;

    if (part->exclude != 0)
        flags |= 0x80;
    if (part->option10 != 0)
        flags |= 0x100;
    if (part->shape != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    if (func_081B70(&low, &high, node->owner))
        Insert(node, &low, &high, flags, IsLarge(&low, &high));
    else
        Unlink(node);
}

static inline Object *GetGuard(Object *object, Setup *setup, unsigned int slot)
{
    return func_193920(object, setup->wave, slot);
}

static inline void Spring(float *value, float *speed, float target, float rate, float drag, float limit, int steps)
{
    for (int i = 0; i < steps; i++) {
        *speed = (target - *value) * rate - *speed * drag;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

/* An object without data: its constructor and destructor have no code. */
struct Scope {
    Scope() {}
    ~Scope() {}
};

static inline int Gather(Vec3 *low, Vec3 *high, int mask, int value)
{
    Entry **list = D_0024A648;

    for (unsigned int i = 0; i < 2; i++)
        list += func_0956D0(list, &D_0024A578[i], low, high, mask, value);
    return list - D_0024A648;
}

static inline int GatherAround(const Vec3 *center, float radius, int mask, int value)
{
    Vec3 low;
    Vec3 high;

    low.x = center->x - radius;
    low.y = center->y - radius;
    low.z = center->z - radius;
    high.x = center->x + radius;
    high.y = center->y + radius;
    high.z = center->z + radius;
    return Gather(&low, &high, mask, value);
}

static inline Part *GetPart(Object *object)
{
    return &object->model->parts[object->part];
}

static inline Object *GetShape(Entry *entry, void **shape, void **exclude)
{
    Object *object = 0;
    Part *part;

    *shape = 0;
    *exclude = 0;
    switch (entry->kind) {
    case 2:
        part = GetPart(entry->object);
        object = entry->object;
        *shape = part->shape;
        *exclude = part->exclude;
        break;
    case 3:
        object = entry->object;
        *shape = object->model->shape;
        *exclude = 0;
        break;
    case 4:
        object = entry->object;
        *shape = object->model->shape;
        *exclude = 0;
        break;
    default:
        *shape = 0;
        *exclude = 0;
        break;
    }
    return object;
}

void func_190D38(Object *object, float step)
{
    Setup *setup = object->setup;
    Node *node = object->node;
    float height;

    if (object->mode >= 2 && object->mode <= 5) {
        D_0024FFC0.flag63 = 0;
        if (func_069508(&D_0024FFC0)) {
            D_00221398 = 1;
        } else if (D_00221398 && !func_069508(&D_0024FFC0)) {
            Matrix *view = GetView();

            func_001768(0, D_00001398, &D_003B1D10, view, D_003B1D50, -(0.10000001f * STEP));
            D_00221398 = 0;
        } else {
            Vec4 from;
            Vec4 to;

            if (D_00221394 < 1.0f) {
                D_00221394 += (1.0f / 50.0f);
                if (D_00221394 > 0.5f) {
                    D_00221394 = 1.0f;
                    func_087C40(2);
                }
            }
            GetCameraPlace((Vec3 *)&from);
            from.w = 1.0f;
            GetCameraTarget(&to);
            AimCamera(&from, &to);
        }
    } else if (func_001160(0) == &D_003B1D10) {
        func_001088(0, D_00003030, 0);
    }
    height = object->position.y;
    switch (object->mode) {
    case 0:
        for (unsigned int i = 0; i < 20; i++) {
            if (setup->crew[i]->model->hash == 0x96C105E2)
                func_197298(setup->crew[i]);
            else if (setup->crew[i]->model->hash == 0xFD049856)
                func_18D0A8(setup->crew[i]);
        }
        object->mode = 1;
        break;
    case 1: {
        Vec3 position;

        Copy(&position, (Vec3 *)&GetPlayer()->position);
        if (func_084588(setup->start_area, &position)) {
            Matrix *view;
            Vec4 from;
            Vec4 to;

            object->mode = 2;
            setup->stage = 0;
            func_087C40(0);
            view = func_003478();
            GetCameraPlace((Vec3 *)&from);
            from.w = 1.0f;
            GetCameraTarget(&to);
            AimCamera(&from, &to);
            func_001088(0, D_00001398, &D_003B1D10);
            func_001768(0, D_00001398, &D_003B1D10, view, D_003B1D50, -(1.0f / 50.0f));
        }
        break;
    }
    case 2:
        if (setup->hum == 0)
            PlaySound(object, D_00221428, &setup->hum);
        D_0024FFC0.fall_speed = -0.16f;
        object->position.y -= 0.16f;
        if (setup->wave < 2 && object->position.y <= D_0023DC98[setup->wave]) {
            StopSound(&setup->hum);
            object->mode = 4;
            object->timer = 1.75f;
            setup->slot = 0;
        } else if (object->position.y <= D_0023DC88[setup->stage]) {
            StopSound(&setup->hum);
            object->mode = 3;
            setup->guard = 0;
        }
        break;
    case 3: {
        unsigned int guards;

        if (func_1938A8(object, setup->stage, setup->guard)->flags & 6)
            setup->guard++;
        guards = func_193860(object, setup->stage);
        if (setup->guard >= guards) {
            setup->stage++;
            if (setup->stage < 4) {
                object->mode = 2;
            } else {
                PlaySound(object, D_0022142C, &setup->alarm);
                object->timer = 0.0f;
                object->mode = 5;
                object->count = 0;
            }
        }
        break;
    }
    case 4: {
        int alive;

        D_0024FFC0.fall_speed = -(1.0f / 25.0f);
        if (setup->hum == 0)
            PlaySound(object, D_00221428, &setup->hum);
        object->timer += step;
        object->position.y -= (1.0f / 25.0f);
        if (object->timer >= 1.75f && setup->slot < 4) {
            Vec2 point;
            Object *guard = GetGuard(object, setup, setup->slot);

            Flatten(&point, (Vec3 *)&GetPlayer()->position);
            func_1ABCF0(guard, &object->position.y, &point, object);
            setup->slot++;
            object->timer = 0.0f;
        }
        alive = 0;
        for (unsigned int i = 0; i < 4; i++) {
            if (GetGuard(object, setup, i)->flags & 1) {
                alive = 1;
                break;
            }
        }
        if (!alive) {
            StopSound(&setup->hum);
            setup->wave++;
            object->mode = 2;
        }
        break;
    }
    case 5: {
        Vec3 position;

        Copy(&position, (Vec3 *)&GetPlayer()->position);
        if (setup->hum == 0)
            PlaySound(object, D_00221428, &setup->hum);
        if (func_084588(setup->shaft_area, &position)) {
            D_0024FFC0.fall_speed = -0.16f;
            object->position.y -= 0.16f;
        } else {
            object->position.y -= 0.48f;
        }
        if (func_084588(setup->shaft_area, &position) && object->position.y < -76.0f)
            func_0B5290(0, func_130878(0x15E4), 0, 0);
        if (object->position.y > -76.0f || object->position.y < -90.0f) {
            object->timer -= step;
            if (object->timer <= 0.0f) {
                Vec3 offset;
                float angle = RandAngle();
                int slot;

                offset.x = cosf(angle);
                offset.z = sinf(angle);
                ScaleFlat(&offset, 8.3f);
                MoveFlat(&offset, (Vec3 *)&object->position);
                slot = RandomIndex(3);
                setup->spark_x[slot] = offset.x;
                setup->spark_z[slot] = offset.z;
                object->timer = RandomRange(0.1f, 0.3f);
            }
            for (unsigned int i = 0; i < setup->ring_count; i++) {
                Vec3 at;

                Set(&at, setup->ring_x[i], object->position.y, setup->ring_z[i]);
                func_0DFE18(&at, &D_00230D88, &D_003B1CC0, &setup->trail[i]);
            }
            for (unsigned int i = 0; i < 4; i++) {
                Vec3 at;
                Vec3 direction;
                float angle;
                float speed;
                float life;

                Set(&at, setup->spark_x[i], object->position.y, setup->spark_z[i]);
                direction.y = 0.0f;
                angle = RandAngle();
                direction.x = cosf(angle);
                direction.z = sinf(angle);
                ScaleFlat(&direction, 0.3f);
                Accumulate(&direction, &D_00230D88);
                speed = RandomRange(D_0023DCB8.speed_low, D_0023DCB8.speed_high);
                life = RandomRange(D_0023DCB8.life_low, D_0023DCB8.life_high);
                func_0DC028(D_0023DCB8.group, &at, &direction, speed, D_0023DCB8.length, D_0023DCB8.width, D_0023DCB8.color,
                            D_0023DCB8.fade, D_0023DCB8.thin, life, 0, 0.0f, 0, 0);
            }
        }
        if ((!func_084588(setup->shaft_area, &position) && D_0024FFC0.position.y < -84.0f && D_0024FFC0.grounded == 0) ||
            position.y < -92.0f) {
            object->count++;
            if (object->count >= 20) {
                Unlink(object->node);
                StopSound(&setup->alarm);
                object->mode = 6;
                func_001088(0, D_00001398, &D_003B1DC0);
                LookDown(&D_003B1DC0);
                if (position.y >= -92.0f) {
                    object->position.y = -92.0f;
                    func_03A3C0(0);
                    func_087C40(0);
                }
                object->count = 0;
            }
        }
        break;
    }
    case 6: {
        bool riding = false;

        if (D_0024FFC0.support == object) {
            riding = true;
            D_0024FFC0.position.y = D_0024FFC0.body->position.y = object->position.y + 1.0f;
        } else {
            func_03A3C0(0);
        }
        if (object->count == 0) {
            if (object->position.y <= -109.0f) {
                Matrix place;

                CopyMatrix(&place, (Matrix *)object);
                if (riding) {
                    func_03A858(0x2A);
                    Copy((Vec3 *)&place.position, (Vec3 *)&GetPlayer()->position);
                } else {
                    Copy((Vec3 *)&place.position, (Vec3 *)&object->position);
                }
                PlaySound(object, D_00221434, 0);
                StopSound(&setup->hum);
                Shake(3.0f, 0.0f, 0.75f);
                place.position.y += 3.0f;
                func_070FA8(object, D_003B1C20, D_00228130);
                object->count++;
                object->timer = 0.0f;
                object->flags |= 0x20;
                setup->ring_count = 0;
                func_1BFB10(D_0023DD10, D_0023DCF8, D_0023DD28[0], object, &D_00230D88);
                func_1BFB10(D_0023DD10, D_0023DCF8, D_0023DD28[1], object, &D_00230D88);
                func_1BFB10(D_0023DD10, D_0023DCF8, D_0023DD28[2], object, &D_00230D88);
                func_1BFB10(D_0023DD10, D_0023DCF8, D_0023DD28[3], object, &D_00230D88);
                for (unsigned int i = 0; i < 15.0f; i++)
                    func_194860((Vec3 *)&object->position);
            } else {
                object->position.y -= (0.6666667f * STEP);
            }
        } else if (object->count < 10) {
            object->timer += step;
            if (object->timer >= 0.75f) {
                Matrix place;
                Vec2 offset;
                float distance;

                CopyMatrix(&place, (Matrix *)object);
                Circle(&offset, RandAngle());
                distance = RandomRange(0.0f, 6.5f);
                offset.x *= distance;
                offset.z *= distance;
                place.position.x += offset.x;
                place.position.z += offset.z;
                place.position.y += 10.0f;
                func_070FA8(&place, D_003B1C20, D_00228130);
                if (riding) {
                    Copy((Vec3 *)&place.position, (Vec3 *)&GetPlayer()->position);
                    place.position.y += 3.0f;
                    func_070FA8(&place, D_003B1C20, D_00228130);
                }
                object->timer = RandomRange(0.0f, 0.75f);
                object->count++;
            }
            {
                Vec3 at;
                float angle = RandAngle();
                float distance;
                float spin;

                at.x = cosf(angle);
                at.z = sinf(angle);
                distance = RandomRange(0.0f, 8.5f);
                at.y = 0.0f;
                at.x *= distance;
                at.z *= distance;
                spin = RandomRange(-(0.20000002f * STEP), (0.20000002f * STEP));
                rand();
                func_0DB010(2, &at, &D_00230D88, (0.10000001f * STEP), 0.3f, 0xCC666666, 0, 1.3f, -0.00108f, spin, object, 3, 3);
            }
        } else {
            if (D_0024FFC0.position.y <= -92.0f) {
                func_04A430(&D_0024FFC0);
                return;
            }
            object->mode = 7;
            func_001088(0, D_00003030, 0);
            func_087C40(2);
        }
        break;
    }
    case 7: {
        Vec3 position;

        Copy(&position, (Vec3 *)&GetPlayer()->position);
        if (func_084588(setup->exit_area, &position)) {
            func_0B5290(0, func_130878(0x15E3), 0, 0);
            if (func_087DE0(2) & 0x1000) {
                object->mode = 8;
                setup->anchor->position.y = -109.5f;
                setup->crew[0]->position.y = -107.0f;
                func_001088(0, D_00001398, &D_003B1DC0);
                LookDown(&D_003B1DC0);
                PlaySound(object, D_00221430, 0);
                func_087C40(0);
                func_03A3C0(0);
                setup->panel->flags &= ~1;
                setup->lower->flags &= ~0x20;
                setup->upper->flags &= ~0x20;
                object->timer = 0.0f;
            }
        }
        break;
    }
    case 8: {
        Object *member;

        func_03A3C0(0);
        object->timer += step;
        if (object->timer <= 5.0f) {
            float *height;

            member = setup->anchor;
            height = &member->position.y;
            if (D_00221424)
                member->position.y += (1.0f / 25.0f);
            else
                setup->crew[0]->position.y = -89.227f;
            if (*height > -107.0f) {
                Object *cage = setup->crew[0];

                if (cage->flags & 0x20)
                    func_18D118(cage);
                cage->position.y += 0.0532f;
            }
        } else {
            Player *player = &D_0024FFC0;
            Vec4 *heading;

            Copy((Vec3 *)&player->position, &D_0023DCA0);
            heading = &player->heading;
            member = setup->crew[0];
            Subtract((Vec3 *)heading, (Vec3 *)&member->position, (Vec3 *)&player->position);
            Normalize((Vec3 *)heading);
            Copy((Vec3 *)&player->facing, (Vec3 *)heading);
            Copy4(&player->forward, heading);
            Cross((Vec3 *)&player->right, &D_00230D88, (Vec3 *)&player->forward);
            player->right.w = 0.0f;
            Normalize((Vec3 *)&player->right);
            Cross((Vec3 *)&player->up, (Vec3 *)&player->forward, (Vec3 *)&player->right);
            player->up.w = 0.0f;
            func_0038F0(heading, 10000, 3, 1.0f);
            func_087C40(2);
            func_001088(0, D_00003030, 0);
            object->mode = 9;
            setup->ground = player->ground;
            Copy(&player->look, (Vec3 *)&player->forward);
            player->look.y = 0.0f;
            setup->anchor->position.y = -92.0f;
            setup->crew[0]->flags &= ~0x10;
            setup->crew[0]->position.y = -89.227f;
            for (unsigned int i = 4; i < 20; i++) {
                if (setup->crew[i]->model->hash == 0x96C105E2)
                    func_197308(setup->crew[i]);
            }
            func_027360(2, 1, 0xFF);
            func_018EA0(&D_002213A0, 0, 1);
        }
        break;
    }
    case 9: {
        Player *player = &D_0024FFC0;
        Object *exit;
        Object *anchor;

        player->flag45 = 0;
        player->flag32 = 0;
        exit = setup->exit;
        anchor = setup->anchor;
        if (exit->mode == 1) {
            exit->timer += (1.0f / 25.0f);
            if (exit->timer > 1.0f)
                exit->timer = 1.0f;
            exit->position.y = EASE(setup->exit_height, 10.8f, exit->timer);
            Notify(exit);
            if (exit->timer == 1.0f)
                object->flags |= 0x10;
        }
        setup->ground = Settle(setup->ground, player->ground, 10.0f);
        if (!setup->rising) {
            func_0039A8(50, 0.12f, 0);
            func_003A00(50, 0.12f, 0);
            func_003A28(50, 0.12f, 0);
            func_0039D0(50, 0.12f, 0);
            setup->ground = player->floor;
            if (player->support == setup->crew[0])
                setup->rising = 1;
            if (GetPlayer()->position.y > 10.0f && exit->mode == 0) {
                for (unsigned int i = 0; i < 20; i++) {
                    if (setup->crew[i]->model->hash == 0x96C105E2)
                        func_197308(setup->crew[i]);
                }
                func_027360(2, 2, 0xFF);
                func_018EA0(&D_002213E0, 0, 1);
                exit->mode = 1;
                exit->flags &= ~0x20;
                exit->position.y = anchor->position.y - 5.0f;
                exit->timer = 0.0f;
                setup->exit_height = exit->position.y;
                Notify(exit);
                break;
            }
        }
        if (player->support != 0) {
            setup->target_height = player->support->position.y;
        } else if (player->action == 0x18) {
            setup->target_height = player->position.y + 2.0f;
            D_0022138C = 0.012f;
        } else if (!setup->rising && setup->ground < -79.0f) {
            setup->target_height = player->position.y;
        }
        if (anchor->position.y < 10.0f) {
            float target;

            if (D_00221424) {
                if (func_03A600(player))
                    anchor->position.y += setup->speed * 0.5f;
                else
                    anchor->position.y += setup->speed;
            }
            target = D_0022138C;
            if (setup->target_height - anchor->position.y > 3.0f)
                target = 0.12f;
            Spring(&setup->speed, &setup->trail[0], target, 0.1f, 0.2f, 0.24f, Min((int)(D_0020791C * 59.998802f), 2));
        } else {
            anchor->position.y = 10.0f;
        }
        for (unsigned int i = 1; i < 4; i++) {
            Object *member = setup->crew[i];
            Vec3 target;
            Vec3 delta;
            float length;
            float move;

            if ((member->flags & 0x200010) != 0x200010) {
                if (!(member->flags & 0x10))
                    continue;
                if (player->support != setup->crew[D_0023DD38[i - 1]])
                    continue;
            }
            if (!(member->flags & 0x200000)) {
                member->flags &= ~0x20;
                member->position.y = setup->landing->position.y;
                member->flags |= 0x200000;
            }
            func_18D038(member, &target);
            Subtract(&delta, &target, (Vec3 *)&member->position);
            length = Normalize(&delta);
            move = length <= 0.28f ? length : 0.28f;
            AddScaled((Vec3 *)&member->position, (Vec3 *)&member->position, &delta, move);
            Notify(member);
            if (move == length)
                member->flags &= ~0x10;
        }
        for (unsigned int i = 1; i < 20; i++) {
            if (setup->crew[i]->model->hash != 0xFD049856)
                setup->crew[i]->flags &= ~0x20;
        }
        float distance = 0.0f;
        Contact contact;
        Vec3 center;
        Scope scope; /* unused; the retail frame reserves these 4 bytes */
        int count;
        Entry **entry;
        Entry **end;

        Copy(&center, (Vec3 *)&func_003478()->position);
        count = GatherAround(&center, 4.0f, 0x28, 0);
        entry = D_0024A648;
        end = entry + count;
        for (; entry != end; entry++) {
            void *shape;
            void *exclude;
            Entry *item = *entry;
            Object *owner = GetShape(item, &shape, &exclude);

            if (shape != 0 && item->kind == 2) {
                Object *member = item->object;

                if (member->model->hash == 0x96C105E2 && member != exit) {
                    Vec3 point;

                    if (func_1110C8(&distance, &point, &contact.normal, &contact.surface, &center, shape, owner, 0, 4.0f))
                        member->flags |= 0x20;
                }
            }
        }
        {
            Vec3 position;

            Copy(&position, (Vec3 *)&GetPlayer()->position);
            if (func_084588(setup->shaft_area, &position)) {
                if (player->position.y < -10.0f) {
                    Vec3 at;
                    Vec3 direction;
                    float *axes;
                    float ahead;
                    float side;
                    float angle;

                    AddScaled(&at, (Vec3 *)&player->position, (Vec3 *)&player->forward, 0.0f);
                    setup->gate->gate_setup->blocked = 0;
                    func_0033D0(0);
                    direction.x = at.x - 46.822f;
                    direction.y = 0.0f;
                    direction.z = at.z + 9.6f;
                    NormalizeOr(&direction, &D_00230D98);
                    axes = func_003488();
                    side = -Dot(&direction, (Vec3 *)&axes[0]);
                    ahead = -Dot(&direction, (Vec3 *)&axes[6]);
                    angle = atan2f(ahead, side);
                    angle = WrapAngle(angle + -0.3f);
                    func_003720(10, 0, 11.5f, (3.0f / 50.0f));
                    func_003780(10, angle, (3.0f / 50.0f), 0);
                    func_003870(-0.22f, 10, (3.0f / 50.0f), 0);
                    func_003BD8(0);
                } else {
                    setup->gate->gate_setup->blocked = 1;
                }
            } else {
                setup->rising = 0;
                setup->gate->gate_setup->blocked = 1;
            }
        }
        break;
    }
    }
    if (height != object->position.y)
        Refresh(object, node);
    func_193F38(object);
}
