/* RAC5 role
 * Symbol: func_1A0E08
 * Name: Lvl07Tower::update
 * Kind: descriptive
 * Subsystem: Level 7 / Tower
 * Confidence: high
 * Behavior: Runs the tower of level 7 once per frame. In the first state it
 *   plays its sound and raises the tower by one step every tenth of a second,
 *   ten times, then clears a flag of the linked machine and starts the second
 *   state. There it swings the tower with growing speed toward the direction
 *   of the first segment of its path until the up axis has reached it,
 *   straightens the frame, plays the arrival sound and an effect along the up
 *   axis and shakes the camera. While in the second state the bounds of the
 *   tower are entered again into the visibility grid every frame.
 * Evidence: The function is the update callback registered for the class
 *   Lvl07Tower. func_1A1428 takes the object and a rise value and is called
 *   with the step number; func_127410 builds a rotation about an axis and
 *   func_1289F8 applies it. The registration of the bounds is the one of
 *   LEVEL_02:1A1508, with the pools at D_00244FF8. func_0127B0 is called with
 *   position, 225, 2500, 0, 75, 75 and 0.35, read here as a camera shake; the
 *   byte D_003AC808+0x94 is only seen to be 1 during one call.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1A2298
 */

/* LEVEL_07.REL:0x1A2298 */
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
} Rotation;

typedef struct Object Object;

typedef struct {
    char pad00[0xC];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x3F - 0x08];
    unsigned char kind;
} Model;

typedef struct Node {
    struct Node *next;
    char pad04[0xE - 0x04];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    struct Node **link;
} Node;

typedef struct {
    int word_00;
    Vec4 *points;
    float *lengths;
} Path;

typedef struct {
    char pad00[0x61];
    unsigned char flags;
} Machine;

typedef struct {
    Path *path;
    Machine *machine;
    float swing;
    float word_0C;
} Config;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char entry;
    unsigned char state;
    unsigned char step;
    char pad47[0x54 - 0x47];
    Config *config;
    Node *node;
    char pad5C[0x64 - 0x5C];
    int flags;
    char pad68[0x70 - 0x68];
    float timer;
};

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

typedef struct {
    char pad00[0x94];
    unsigned char silent;
} EffectState;

typedef struct {
    char pad00[4];
} EmitterSettings;

extern int D_0021D0BC;
extern Sound *D_0021D0F8;
extern Sound *D_0021D0FC;
extern Vec3 D_0022CB88;
extern Pool D_00244FF8[];
extern EffectState D_003AC808;
extern EmitterSettings D_003AC8A8;

extern float sqrtf(float x);
extern void func_0127B0(Vec3 *position, float a, float b, float c, float d, float e, float f);
extern int func_014F20(const Vec3 *axis, const Vec3 *direction);
extern void func_082B38(Object *object, Sound *sound, int a2, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float distance, float falloff);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0973F8(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1053E0(int emitter, int count, EmitterSettings *settings, Vec3 *start, Vec3 *end, Vec3 *up);
extern void func_127410(Rotation *out, const Vec3 *axis, float angle);
extern void func_1289F8(Object *out, const Object *in, const Rotation *turn);
extern void func_1A1428(Object *object, float rise);

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0)
        func_082B38(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->distance, sound->falloff);
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f))
        Scale(v, 1.0f / sqrtf(square));
}

static __inline__ float Signed(float angle, const Vec3 *axis, const Vec3 *direction)
{
    if (func_014F20(axis, direction))
        angle = -angle;
    return angle;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    Model *model = object->model;
    ModelEntry *entry = &model->entries[object->entry];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag_0C == 0)
        flags = plain;
    if (entry->flag_10 != 0)
        flags |= 0x100;
    if (entry->flag_14 != 0)
        flags |= 0x200;
    if (model->kind == 1)
        flags |= 0x800;
    if (((unsigned int)object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static __inline__ void Relink(Node *node, int far, Vec4 *low, Vec4 *high, unsigned int flags)
{
    int index = far;

    Unlink(node);
    node->far = far;
    func_0973F8(&D_00244FF8[index], node, low, high, flags);
}

void func_1A0E08(Object *object)
{
    Config *config = object->config;
    Node *node = object->node;
    Vec4 first;  /* swing axis, end of the arrival effect, low corner of the bounds */
    Vec4 second; /* direction of the path, high corner of the bounds */

    switch (object->state) {
    case 0:
        if (object->step < 10) {
            if (object->step == 0)
                PlaySound(object, D_0021D0F8);
            object->timer -= (1.0f / 25.0f);
            if (object->timer <= 0.0f) {
                func_1A1428(object, (float)object->step);
                object->step++;
                object->timer = 0.1f;
            }
        } else if (object->step == 10) {
            config->machine->flags &= ~1;
            object->flags &= ~0x20;
            D_003AC808.silent = 1;
            func_1A1428(object, 0.0f);
            D_003AC808.silent = 0;
            config->swing = 0.0f;
            config->word_0C = 0.0f;
            object->state = 1;
            object->timer = 0.0f;
            object->step = 0;
        }
        break;
    case 1: {
        Path *path = config->path;
        unsigned int flags;

        if (object->step == 0) {
            Rotation turn;
            float angle;

            Sub((Vec3 *)&second, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
            Scale((Vec3 *)&second, 1.0f / path->lengths[0]);
            Cross((Vec3 *)&first, (Vec3 *)&second, &D_0022CB88);
            config->swing += (0.0033333338797092438f * STEP * STEP);
            if (config->swing > (0.10000000894069672f * STEP))
                config->swing = (0.10000000894069672f * STEP);
            angle = Signed(config->swing, (Vec3 *)&first, (Vec3 *)&second);
            func_127410(&turn, (Vec3 *)&first, angle);
            func_1289F8(object, object, &turn);
            if (object->up.y <= second.y) {
                object->up.y = second.y;
                Normalize((Vec3 *)&object->up);
                Cross((Vec3 *)&object->right, (Vec3 *)&object->up, (Vec3 *)&object->forward);
                object->step++;
            }
        } else if (object->step == 1) {
            AddScaled((Vec3 *)&first, (Vec3 *)&object->position, (Vec3 *)&object->up, 10.0f);
            PlaySound(object, D_0021D0FC);
            func_1053E0(D_0021D0BC, 30, &D_003AC8A8, (Vec3 *)&object->position, (Vec3 *)&first, &D_0022CB88);
            object->step++;
        } else if (object->step == 2) {
            object->flags |= 0x10;
            func_0127B0((Vec3 *)&object->position, 225.0f, 2500.0f, 0.0f, 75.0f, 75.0f, 0.35f);
        }
        flags = NodeFlags(object) | 0x10;
        if (func_083F28(&first, &second, node->owner))
            Relink(node, IsFar(&first, &second), &first, &second, flags);
        else
            Unlink(node);
        break;
    }
    }
}
