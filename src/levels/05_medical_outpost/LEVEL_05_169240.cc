/* RAC5 role
 * Symbol: func_169240
 * Name: FlyingHypo::update
 * Kind: descriptive
 * Subsystem: Enemies / Flying hypodermic behavior
 * Confidence: high
 * Behavior: Runs one frame of the FlyingHypo enemy by the state byte at
 *   0x45. It places itself at the first two points of its path, flies along
 *   the path until the player enters its trigger volume, attacks, shows a
 *   colour flash when it appears or vanishes, falls and breaks up when killed,
 *   and flies straight in from a spawner before it is taken away. It keeps the
 *   enemy in the grid of nearby objects when it joins its group.
 * Evidence: The class callback table names this address FlyingHypo::update.
 *   func_16A9E8 is the state change, func_16BD30 tests the player against the
 *   trigger volume, func_014D08 steps along the path, func_075DD8 advances the
 *   colour flash D_001F6A70, and func_162870 returns the slot to the spawner.
 *   State names are inferred from these calls.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x169240; one complete USA placement
 */

/* LEVEL_05.REL:0x169240 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Path {
    char pad_00[4];
    Vec4 *points;
} Path;

typedef struct Group Group;
typedef struct Creature Creature;

typedef struct Setup {
    char pad_00[0x14];
    Path *path;
    char pad_18[0x14];
    Group *group;
    char pad_30[4];
    void *spawner;
    unsigned char shake;
} Setup;

typedef struct Link {
    struct Link *next;
    char pad_04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char region;
    Creature *owner;
    struct Link *previous;
} Link;

typedef struct Fade {
    float step;
    float time;
    float angle;
    unsigned char phase;
} Fade;

typedef struct State {
    Link link;
    char pad_18[0x10];
    Vec4 push;
    float recovery;
    char pad_3C[0x44];
    Fade fade;
    unsigned char member;
    unsigned char next_state;
    unsigned char point;
    unsigned char moving;
    unsigned char slot;
} State;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct Instance {
    char pad_00[8];
    float speed;
    char pad_0C[0xD0];
    void (*pose)(Creature *o);
} Instance;

struct Creature {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char variant;
    unsigned char state;
    unsigned char mode;
    char pad_47;
    Instance *instance;
    char pad_4C[8];
    Setup *setup;
    State *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
    char pad_74[3];
    unsigned char byte_77;
    unsigned int control;
};

typedef struct FadeTarget {
    Creature *object;
    unsigned char mode;
    float lift;
} FadeTarget;

typedef struct Flash Flash;

typedef struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern "C" {
extern float D_001F6A50[];
extern float D_001F6A60[];
extern Flash D_001F6A70;
extern struct {
    Sound *value;
} D_001F6AA4;
extern Vec4 D_00206D88;
extern float D_0020F298[];
extern char D_001FE260[];
extern Grid D_0021B3F8[];

extern int rand(void);
extern float sqrtf(float x);
extern int func_014D08(Vec4 *position, Path *path, unsigned char *index, int forward, Vec4 *direction, float *progress, float speed);
extern int func_016670(Vec4 *position, int *count, char *effect, float radius);
extern int func_01EBC0(Vec4 *hit, Vec4 *normal, Vec4 *position, int mask, int value, float radius);
extern void func_072260(Creature *o, float *settings, char *table);
extern void func_072FA8(Creature *o);
extern void func_073400(Creature *o);
extern void func_074060(Creature *o);
extern void func_075DD8(FadeTarget *target, Flash *flash, Fade *fade);
extern void func_079CF8(Creature *o, int notify);
extern int func_07A140(Creature *o, int channel);
extern void func_07A398(Creature *o, unsigned int animation, float blend, int a, int b, float start);
extern void func_07E070(Creature *o, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern int func_07F460(Vec4 *low, Vec4 *high, Creature *o);
extern void func_07FE28(Creature *o);
extern void func_092C68(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_15FF38(Group *group, Creature *o, Setup *setup, float width, float height);
extern void func_162870(void *spawner, unsigned int slot);
extern int func_16A5F0(Creature *o);
extern void func_16A9E8(Creature *o, int state);
extern int func_16AEA0(Creature *o, float *spring, float speed, float range);
extern void func_16B290(Creature *o);
extern void func_16BC90(Creature *o, Vec4 *target);
extern void func_16BCB8(Creature *o, Vec4 *target);
extern int func_16BD30(Creature *o);
extern void func_16BD60(Creature *o, int flag);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void SetAxes(Creature *o, const Vec4 *up)
{
    Normalize(&o->forward);
    o->forward.w = 0.0f;
    Cross(&o->right, up, &o->forward);
    o->right.w = 0.0f;
    Normalize(&o->right);
    Cross(&o->up, &o->forward, &o->right);
    o->up.w = 0.0f;
}

static inline unsigned int GetFlag(const Creature *o, int bit)
{
    return ((unsigned int)o->flags >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Creature *o)
{
    const Variant *variant = &o->type->variants[o->variant];
    unsigned int flags = (o->flags & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (o->type->kind == 1)
        flags |= 0x800;
    if (GetFlag(o, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, link->owner)) {
        int region = SelectGrid(high.x - low.x, high.z - low.z);

        link->region = region;
        func_092C68(&D_0021B3F8[region], link, &low, &high, flags);
    }
}

static inline bool IsDone(const Fade *fade)
{
    return fade->phase == 3;
}

static inline int Blend(int from, int to, float amount)
{
    return from + (int)((to - from) * amount);
}

extern "C" void func_169240(Creature *o)
{
    Setup *setup = o->setup;
    State *data = o->data;

    o->flags |= 0x40;
    data->recovery += 1.0f / 30.0f;
    switch (o->state) {
    case 0:
        data->member = func_15FF38(setup->group, o, setup, 0.5f, 0.5f);
        InsertLink(&data->link, GetRegionFlags(o) | 0x1010);
        o->flags |= 0x20;
        func_07FE28(o);
        func_16A9E8(o, 13);
        break;
    case 1: {
        Path *path;

        data->member = func_15FF38(setup->group, o, setup, 0.5f, 0.5f);
        path = setup->path;
        Copy(&o->position, &path->points[0]);
        Subtract(&o->forward, &path->points[1], &o->position);
        SetAxes(o, &D_00206D88);
        data->point = 1;
        InsertLink(&data->link, GetRegionFlags(o) | 0x1010);
        func_16A9E8(o, 8);
        break;
    }
    case 3:
        o->flags |= 0x20010;
        o->control &= 0xFFF0FFFF;
        o->flags |= 0x200000;
        o->color = 0xFFFFFF;
        func_16A9E8(o, 15);
        o->byte_77 = 30;
        break;
    case 4:
        func_16A5F0(o);
        func_16A9E8(o, data->next_state);
        break;
    case 5:
        data->member = func_15FF38(setup->group, o, setup, 0.5f, 0.5f);
        InsertLink(&data->link, GetRegionFlags(o) | 0x1010);
        func_16A9E8(o, 7);
        break;
    case 7:
        if (func_16BD30(o))
            func_16A9E8(o, 9);
        break;
    case 8:
        if (func_16BD30(o)) {
            func_16A9E8(o, 9);
        } else {
            Vec4 target;

            func_16BD60(o, 1);
            func_16BC90(o, &target);
            func_014D08(&target, setup->path, &data->point, 1, 0, 0, 0.20000002f);
            func_16BCB8(o, &target);
            func_16AEA0(o, D_001F6A50, 0.13333334f, 0.5f);
        }
        break;
    case 9:
        func_16B290(o);
        break;
    case 10:
        if (func_16BD30(o)) {
            func_16A9E8(o, 9);
        } else if (o->mode == 0) {
            if (func_07A140(o, 0)) {
                func_07A398(o, 2, Random(0.125f, 0.5f), 0, 1, 0.0f);
                o->mode = 1;
            }
        } else if (o->mode == 1) {
            o->timer += 1.0f / 30.0f;
            if (o->timer >= 2.0f) {
                switch (data->next_state) {
                case 1:
                    func_16A9E8(o, 8);
                    break;
                case 0:
                default:
                    func_16A9E8(o, 12);
                    break;
                }
            }
        }
        break;
    case 11: {
        FadeTarget target;

        target.mode = 0;
        target.object = o;
        target.lift = 0.0f;
        func_075DD8(&target, &D_001F6A70, &data->fade);
        if (setup->shake)
            func_016670(&o->position, 0, 0, 30.0f);
        if (IsDone(&data->fade)) {
            data->link.flags &= ~8;
            if (D_001F6AA4.value) {
                Sound *sound = D_001F6AA4.value;

                func_07E070(o, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
            }
            func_16A9E8(o, 9);
        }
        break;
    }
    case 12: {
        FadeTarget target;

        target.object = o;
        target.mode = 1;
        target.lift = 0.75f;
        func_075DD8(&target, &D_001F6A70, &data->fade);
        if (IsDone(&data->fade))
            func_16A9E8(o, 13);
        break;
    }
    case 13:
        o->color = 0xFFFFFF;
        if (func_16BD30(o)) {
            o->flags &= ~0x800;
            o->flags &= ~0x400;
            func_16A9E8(o, 11);
            o->control = (o->control & 0xFFF0FFFF) | 0x20000;
        }
        break;
    case 14:
        if (o->mode == 0) {
            Vec4 target;
            Vec4 hit;
            Vec4 normal;

            o->timer += 1.0f / 30.0f;
            Add(&target, &o->position, &data->push);
            data->push.y -= 0.05f;
            func_16BCB8(o, &target);
            func_16AEA0(o, D_001F6A60, 1.0f, 0.5f);
            if (func_01EBC0(&hit, &normal, &o->position, 0xA68, 0x200, 0.1f) || o->timer >= 3.0f) {
                func_072260(o, D_0020F298, D_001FE260);
                func_073400(o);
                func_074060(o);
                o->instance->pose = func_072FA8;
                o->mode = 1;
                o->timer = 0.0f;
                o->instance->speed = 0.0f;
            }
        }
        if (o->mode == 1) {
            o->timer += 1.0f / 30.0f;
            if (o->timer >= 1.0f) {
                if (setup->spawner) {
                    func_073400(o);
                    func_074060(o);
                    o->instance->pose = 0;
                    func_162870(setup->spawner, data->slot);
                } else {
                    func_079CF8(o, 1);
                }
            } else {
                o->color = (o->color & 0xFFFFFF) | (Blend(255, 0, o->timer) << 24);
            }
        }
        break;
    case 15:
        if (o->mode == 0) {
            func_07A398(o, 3, 0.125f, 0, 1, 0.0f);
            o->timer = 0.0f;
            o->mode = 1;
        } else if (o->mode == 1) {
            AddScaled(&o->position, &o->position, &o->forward, 0.16833335f);
            o->timer += 0.16833335f;
            if (o->timer >= 8.080001f) {
                func_07A398(o, 0, 0.125f, 0, 1, 0.0f);
                o->mode = 2;
            }
        } else if (o->mode == 2) {
            AddScaled(&o->position, &o->position, &o->forward, 0.16833335f);
            o->timer += 0.16833335f;
            if (o->timer >= 10.1f)
                func_16A9E8(o, 16);
        }
        break;
    case 16:
        AddScaled(&o->position, &o->position, &o->forward, 0.16833335f);
        o->timer += 1.0f / 30.0f;
        if (o->timer >= 1.0f)
            o->flags |= 0x10;
        break;
    case 17:
        if (func_07A140(o, 0)) {
            data->member = func_15FF38(setup->group, o, setup, 0.5f, 0.5f);
            InsertLink(&data->link, GetRegionFlags(o) | 0x1010);
            func_16A9E8(o, 9);
        }
        break;
    case 18:
        if (func_07A140(o, 0))
            func_16A9E8(o, 9);
        break;
    }
}
