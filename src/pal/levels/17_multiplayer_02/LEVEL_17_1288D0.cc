/* RAC5 role
 * Symbol: func_1288D0
 * Name: UpdateBeeMine
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Runs one frame of a thrown bee mine from its state byte at 0x45.
 *   At the start it creates its hive helper, or takes over the farthest one of
 *   the same owner. In flight it tests the path of the frame, spins, grows to
 *   full size and falls; on a hit it lands facing back along its path with
 *   four particles, and it is removed when it stays without ground for thirty
 *   frames or falls too low. After landing it releases five bees at fixed
 *   intervals, waits up to 1500 frames, and ends either with a debris burst
 *   and a sound or by fading out. From the landing on it sinks to the ground
 *   with a small sine bob and refiles its collision record.
 * Evidence: The class callback table names this slot BeeMine::update.
 *   func_146C08 is the accepted spawner of the explosive bees, func_170BC8 and
 *   func_170D20 the accepted creation and reset of the hive helper,
 *   func_12B1A8 the accepted debris burst, func_01EAD8, func_01D240 and
 *   func_01DE00 the accepted collision probes and func_086B98 the accepted
 *   insertion into the collision grids at D_001CF6F8. func_1287B0 is the
 *   accepted step that picks state 6 or 7.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x129B28
 */

/* LEVEL_17.REL:0x129B28 */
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
    float m[9];
} Matrix3;

struct Object;

typedef struct {
    char pad_00[0xF8];
    int level;
} Owner;

typedef struct {
    char pad_00[0xC];
    int shape_0C;
    int shape_10;
    int shape_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Link {
    struct Link *next;
    char pad_04[8];
    unsigned short flags;
    unsigned char kind;
    unsigned char region;
    struct Object *owner;
    struct Link *previous;
} Link;

typedef struct {
    Owner *owner;
    Link link;
    Vec3 acceleration;
    struct Object *hive;
    Vec3 axis;
    unsigned int bees;
    Vec3 velocity;
    float spin;
    float alpha;
    unsigned int frames;
    float scale;
    char pad_58[0x24];
    unsigned int misses;
    float bob;
    float phase;
    unsigned int level;
    unsigned char released;
} State;

typedef struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char variant;
    unsigned char state;
    char pad_46[0x12];
    State *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
    char pad_74[0xC];
} Object;

typedef struct {
    char pad_00[0xC];
    Object *objects;
    char pad_10[0x14];
    unsigned int key;
    char pad_28[8];
    unsigned int count;
    char pad_34[0x10];
} ObjectClass;

typedef struct {
    char pad_00[0x34];
    ObjectClass *classes;
    unsigned int count;
} Registry;

typedef struct {
    char pad_00[0xC];
    float floor;
    char pad_10[0x58];
} Region;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned short part;
    Object *object;
    unsigned int kind;
    char pad_18[8];
} Surface;

typedef struct {
    char pad_00[0x14];
    float near_distance;
    float far_distance;
    float volume;
    float pitch;
} Sound;

struct Voice;

extern "C" {
extern Registry *D_001A7EA0;
extern Sound *D_001B0B24[2];
extern Vec3 D_001C01C8;
extern float D_001C42B0[2];
extern float D_001C42B8[2];
extern float D_001C42C0[2];
extern Region D_001CF6F8[2];
extern const float D_002D3E30;

extern int rand(void);
extern float fabsf(float x);
extern float fmodf(float x, float y);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_015080(float limit, float *out);
extern int func_01D240(Vec3 *hit, Vec3 *center, Vec3 *point, int mask, int reject, float radius);
extern int func_01DE00(float depth, float *hit, Surface *surface, Vec3 *point, int mask, int reject);
extern int func_01EAD8(Segment *segment, float *fraction, Surface *surface);
extern void func_06FF78(Object *object, int notify);
extern void func_073C48(Object *object, Sound *sound, Voice **voice, int loop, int context, int start, unsigned char priority, int fade, float near_distance, float far_distance, float volume, float pitch);
extern int func_074FD0(Vec4 *low, Vec4 *high, Object *object);
extern void func_086B98(Region *region, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0D3560(int blend, Vec4 *start, Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
extern void func_102ED0(Matrix3 *out, Vec3 *axis, float angle);
extern void func_103708(Object *out, Object *object, Matrix3 *turn);
extern void func_1287B0(Object *object);
extern void func_12A6D0(Object *object);
extern void func_12A758(Object *object);
extern void func_12B1A8(Owner *owner, Object *object);
extern Object *func_146C08(Object *object, Object *hive, Vec4 *position, Vec3 *direction, unsigned int slot, unsigned int level);
extern Object *func_170BC8(Object *object, Vec4 *position, Vec3 *direction, Owner *owner);
extern Object *func_170D20(Object *object, Object *hive, Vec4 *position, Vec3 *direction);
extern void func_170DD8(Object *hive, Vec4 *position);
extern void func_170EC0(Object *hive);
extern void func_170F38(Object *hive, Object *bee, unsigned int slot);
extern unsigned int func_18A360(float x);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomBetween(float low, float high)
{
    float range = high - low;

    range *= (float)rand() * 4.656612873077393e-10f;
    return low + range;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void CopyValues(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static inline void GetDirection(Vec3 *out, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k = 1.0f / Sqrt(square);

    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void SetLength(Vec3 *v, float wanted)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = wanted / Sqrt(square);
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Orthonormalize(Object *object)
{
    Normalize((Vec3 *)&object->forward);
    Cross((Vec3 *)&object->right, (Vec3 *)&object->up, (Vec3 *)&object->forward);
    object->right.w = 0.0f;
    Normalize((Vec3 *)&object->right);
    Cross((Vec3 *)&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
    object->up.w = 0.0f;
}

static inline void FaceDirection(Object *object, const Vec3 *direction)
{
    Copy((Vec3 *)&object->forward, direction);
    Cross((Vec3 *)&object->right, &D_001C01C8, (Vec3 *)&object->forward);
    object->right.w = 0.0f;
    Normalize((Vec3 *)&object->right);
    Cross((Vec3 *)&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
    object->up.w = 0.0f;
}

static inline int GetMode(unsigned int i, unsigned int first)
{
    return i > first ? 3 : 1;
}

static inline void SpawnLine(int blend, Vec4 *start, Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, unsigned int color, float alpha, unsigned int index, int texture, float rate, unsigned int tint)
{
    func_0D3560(blend, start, end, size, growth, frames_a, frames_b, turn, spin, color, alpha, GetMode(index, 1), texture, rate, 1, 0, 0, tint);
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return ((unsigned int)object->flags >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->model->variants[object->variant];
    unsigned int flags = (object->flags & 0x1420) | 1 | (variant->shape_0C ? 0x80 : 0);

    if (variant->shape_10)
        flags |= 0x100;
    if (variant->shape_14)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectRegion(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void HideLink(Link *link)
{
    link->flags |= 8;
}

static inline void ShowLink(Link *link)
{
    link->flags &= ~8;
}

static inline void ProbeGround(Link *link, Vec3 *point, float *depth, Surface *surface)
{
    HideLink(link);
    func_01DE00(point->y - D_001CF6F8[0].floor, depth, surface, point, 0x828, 0);
    ShowLink(link);
}

static inline void RemoveLink(Link *link)
{
    if (link->previous) {
        link->previous->next = link->next;
        if (link->next)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static inline Region *GetRegion(int region)
{
    return &D_001CF6F8[region];
}

static inline void FileLink(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    link->region = region;
    func_086B98(GetRegion(region), link, low, high, flags);
}

static inline void RefileLink(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    RemoveLink(link);
    link->region = region;
    func_086B98(GetRegion(region), link, low, high, flags);
}

static inline void InsertLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_074FD0(&low, &high, link->owner))
        FileLink(link, &low, &high, SelectRegion(&low, &high), flags);
}

static inline void MoveLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_074FD0(&low, &high, link->owner))
        RefileLink(link, &low, &high, SelectRegion(&low, &high), flags);
    else
        RemoveLink(link);
}

static inline ObjectClass *FindClass(unsigned int key)
{
    Registry *registry = D_001A7EA0;

    for (unsigned int i = 0; i < registry->count; i++) {
        if (registry->classes[i].key == key)
            return &registry->classes[i];
    }
    return 0;
}

static inline float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831854820251465f);
    if (angle < 0.0f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline const float *Min(const float *a, const float *b)
{
    return (*b < *a) ? b : a;
}

static inline bool Same(float a, float b)
{
    return fabsf(a - b) <= 9.999999747378752e-06f;
}

static inline void SetOwner(Object *bee, Owner *owner)
{
    bee->data->owner = owner;
}

static inline void PlaySound(Object *object, Sound *sound)
{
    if (sound)
        func_073C48(object, sound, 0, 0, 0, 0, 0, 1, sound->near_distance, sound->far_distance, sound->volume, sound->pitch);
}

extern "C" void func_1288D0(Object *object)
{
    State *data = object->data;

    switch (object->state) {
    case 0: {
        Vec3 direction;

        GetDirection(&direction, &data->velocity);
        data->hive = func_170BC8(object, &object->position, &direction, data->owner);
        if (data->hive == 0) {
            ObjectClass *type = FindClass(0xA6FC50BB);

            if (type) {
                Object *farthest = 0;
                Object *end = type->objects + type->count;
                float distance = 0.0f;

                for (Object *hive = type->objects; hive != end; hive++) {
                    if (hive->data->owner == data->owner) {
                        float square = DistanceSquared(&hive->position, &object->position);

                        if (square > distance) {
                            distance = square;
                            farthest = hive;
                        }
                    }
                }
                if (farthest)
                    data->hive = func_170D20(object, farthest, &object->position, &direction);
            }
            if (data->hive == 0) {
                object->state = 8;
                break;
            }
        }
        object->flags &= ~0x20;
        object->state = 1;
        break;
    }
    case 1:
    case 2: {
        Vec3 center;
        Segment segment;
        Surface surface;
        Vec3 hit;
        float fraction;

        HideLink(&data->link);
        Copy(&segment.start, (Vec3 *)&object->position);
        Add(&segment.end, &segment.start, &data->velocity);
        Subtract(&segment.delta, &segment.end, &segment.start);
        if (func_01EAD8(&segment, &fraction, &surface)) {
            if (surface.flags & 8) {
                func_06FF78(data->hive, 1);
                return;
            }
            Vec4 direction;
            Vec4 point;

            Negate((Vec3 *)&direction, &data->velocity);
            direction.y = 0.0f;
            direction.w = 0.0f;
            Normalize((Vec3 *)&direction);
            FaceDirection(object, (Vec3 *)&direction);
            for (unsigned int i = 0; i < 4; i++) {
                Vec4 *start = &point;
                float size;
                float life;

                point.x = object->position.x + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                point.y = object->position.y + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                point.z = object->position.z + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                size = RandomRange(0.75f, 1.0f);
                life = RandomRange(20.8337479f, (35.00069808959961f / STEP));
                Vec4 drift = {0.0f, (0.06000000238418579f * STEP), 0.0f, 0.0f};
                SpawnLine(1, start, &drift, size, 0.0f, life, life - 6.66679955f, 0.0240000002f, 0.0120000001f, 0x80808080, D_002D3E30, i, 11, 0.0f, 0xFFFFFFFF);
            }
            InsertLink(&data->link, GetRegionFlags(object) | 0x10);
            Orthonormalize(object);
            if (data->released)
                object->state = 5;
            else
                object->state = 3;
        } else if (func_01D240(&hit, &center, &segment.end, 0x28, 0, 0.4000000059604645f)) {
            Vec4 direction;
            Vec4 point;

            Negate((Vec3 *)&direction, &data->velocity);
            direction.y = 0.0f;
            direction.w = 0.0f;
            Normalize((Vec3 *)&direction);
            FaceDirection(object, (Vec3 *)&direction);
            for (unsigned int i = 0; i < 4; i++) {
                Vec4 *start = &point;
                float size;
                float life;

                point.x = object->position.x + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                point.y = object->position.y + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                point.z = object->position.z + RandomRange(-0.20000000298023224f, 0.20000000298023224f);
                size = RandomRange(0.75f, 1.0f);
                life = RandomRange(20.8337479f, (35.00069808959961f / STEP));
                Vec4 drift = {0.0f, (0.06000000238418579f * STEP), 0.0f, 0.0f};
                SpawnLine(1, start, &drift, size, 0.0f, life, life - 6.66679955f, 0.0240000002f, 0.0120000001f, 0x80808080, D_002D3E30, i, 11, 0.0f, 0xFFFFFFFF);
            }
            InsertLink(&data->link, GetRegionFlags(object) | 0x10);
            Orthonormalize(object);
            if (data->released)
                object->state = 5;
            else
                object->state = 3;
        } else {
            Matrix3 turn;

            if (object->state == 2 || !(func_01DE00(segment.start.y - D_001CF6F8[0].floor, &fraction, &surface, &segment.start, 0x28, 0) & 0xFF)) {
                object->state = 2;
                data->misses++;
                if (data->misses >= 30) {
                    func_06FF78(data->hive, 1);
                    return;
                }
            }
            func_102ED0(&turn, &data->axis, data->spin);
            Orthonormalize(object);
            func_103708(object, object, &turn);
            if (data->scale < 1.0f) {
                data->scale += (0.25f * STEP);
                if (data->scale > 1.0f)
                    data->scale = 1.0f;
                SetLength((Vec3 *)&object->up, data->scale);
                SetLength((Vec3 *)&object->forward, data->scale);
                SetLength((Vec3 *)&object->right, data->scale);
            }
            Add(&data->velocity, &data->velocity, &data->acceleration);
            Copy((Vec3 *)&object->position, &segment.end);
        }
        if (data->released)
            func_170DD8(data->hive, &object->position);
        ShowLink(&data->link);
        if (func_015080(object->position.y, 0)) {
            func_06FF78(data->hive, 1);
            return;
        }
        break;
    }
    case 3:
        func_170DD8(data->hive, &object->position);
        func_170EC0(data->hive);
        func_12A6D0(object);
        object->state = 4;
        break;
    case 4:
        func_12A758(object);
        object->timer += 1.0f;
        if (object->timer >= 8.0f) {
            Vec3 direction;
            Object *bee;

            GetDirection(&direction, &data->velocity);
            bee = func_146C08(object, data->hive, &object->position, &direction, data->bees, data->level);
            if (bee) {
                SetOwner(bee, data->owner);
                func_170F38(data->hive, bee, data->bees);
                data->bees++;
                object->timer = 0.0f;
            }
        }
        if (data->bees == 5) {
            object->state = 5;
            data->released = 1;
        }
        break;
    case 5:
        func_12A758(object);
        object->timer += 1.0f;
        if (object->timer > 1500.0f)
            func_1287B0(object);
        break;
    case 7:
        func_12B1A8(data->owner, object);
        data->hive = 0;
        object->state = 8;
        object->flags |= 0x20;
        PlaySound(object, D_001B0B24[1]);
        break;
    case 6:
        object->flags |= 0x40;
        object->color = 0xFFFFFFFF;
        data->hive = 0;
        object->state = 8;
        break;
    case 8:
        if (data->alpha != 0.0f) {
            func_12A758(object);
            data->alpha -= (17.0f * STEP);
            if (data->alpha < 0.0f)
                data->alpha = 0.0f;
            object->color = (func_18A360(data->alpha) << 24) | (object->color & 0xFFFFFF);
        } else {
            func_06FF78(object, 1);
            return;
        }
        break;
    }

    if (object->state >= 4) {
        Surface surface;
        Vec3 point;
        float depth;

        depth = 0.0f;
        surface.kind = 0;
        surface.object = 0;
        CopyValues(&point.x, &object->position.x);
        point.y += 0.25f;
        ProbeGround(&data->link, &point, &depth, &surface);
        if (surface.kind) {
            Vec3 previous; /* stored and never read */
            int strong;
            float limit;
            float drop;

            depth -= 0.25f;
            Copy(&previous, (Vec3 *)&object->position);
            data->frames++;
            strong = data->level >= 2;
            data->phase += RandomBetween(D_001C42B8[strong], D_001C42C0[strong]);
            data->phase = WrapAngle(data->phase);
            depth -= data->bob + sinf(data->phase) * D_001C42B0[strong];
            data->bob += (0.10000000149011612f * STEP * STEP);
            if (data->bob > 0.699999988079071f)
                data->bob = 0.699999988079071f;
            limit = (float)data->frames * (0.01111111231148243f * STEP * STEP);
            drop = *Min(&limit, &depth);
            object->position.y -= drop;
            if (data->hive)
                func_170DD8(data->hive, &object->position);
            MoveLink(&data->link, GetRegionFlags(object) | 0x10);
            if (Same(drop, depth))
                data->frames = 0;
        }
    }
}
