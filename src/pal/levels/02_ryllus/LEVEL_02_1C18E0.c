/* RAC5 role
 * Symbol: func_1C18E0
 * Name: StepFallingObject
 * Kind: descriptive
 * Subsystem: Projectiles / Falling object
 * Confidence: high
 * Behavior: Moves a falling object by one frame. It slows the horizontal
 *   velocity by D_003AF038, adds gravity, points the forward axis along the
 *   velocity and rebuilds the other two axes. It adds the velocity to the
 *   position and tests the way from the old to the new tip. When the first
 *   test finds something, the object changes to state 2 and gets the flag
 *   0x400; otherwise it runs a second hit test. Without a hit its bounds are
 *   filed again in one of the two collision grids.
 * Evidence: The gravity step is 0.0111 a frame, func_117C10 and func_1C1F78
 *   are the two hit tests of the path, func_088610 computes the bounds and
 *   func_09BC40 inserts them in D_00246BF8. What the first test looks for and
 *   which weapon the object belongs to are not established.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1C2DC0
 */

/* LEVEL_02.REL:0x1C2DC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[8];
    unsigned int id_20;
    char pad_24[0x34 - 0x24];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

struct Object {
    Vec4 side_00;
    Vec4 forward_10;
    Vec4 up_20;
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    char pad_46[0x54 - 0x46];
    Vec3 *velocity_54;
    Link *link_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct Segment {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
    Vec3 unit;
} Segment;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern float D_003AF038;
extern Grid D_00246BF8[];

extern float sqrtf(float x);
extern int func_088610(void *low, void *high, void *object);
extern void func_09BC40(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_117C10(Segment *segment, int mask);
extern int func_1C1F78(Object *object, Vec4 *from, Vec4 *to);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void AddScaled(Vec3 *d, const Vec3 *s, float scale)
{
    d->x += s->x * scale;
    d->y += s->y * scale;
    d->z += s->z * scale;
}

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void SetPoint(Vec4 *d, const Vec3 *s)
{
    Copy((Vec3 *)d, s);
    d->w = 1.0f;
}

static inline int TestHit(Object *object, const Vec3 *start, const Vec3 *end)
{
    Vec4 from;
    Vec4 to;

    SetPoint(&from, start);
    SetPoint(&to, end);
    return func_1C1F78(object, &from, &to);
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void RemoveLink(Link *link)
{
    if (link->previous_14) {
        link->previous_14->next_00 = link->next_00;
        if (link->next_00)
            link->next_00->previous_14 = link->previous_14;
        link->previous_14 = 0;
    }
}

static inline void FileLink(Link *link, Vec4 *low, Vec4 *high, int wide, unsigned int flags)
{
    RemoveLink(link);
    link->region_0F = wide;
    func_09BC40(&D_00246BF8[wide], link, low, high, flags);
}

static inline void MoveLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, link->owner_10))
        FileLink(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        RemoveLink(link);
}

void func_1C18E0(Object *object)
{
    Vec3 *velocity = object->velocity_54;
    Link *link = object->link_58;
    Segment path;
    int hit;

    Copy(&path.from, (Vec3 *)&object->position_30);
    AddScaled(&path.from, (Vec3 *)&object->forward_10, 0.1f);
    velocity->x *= D_003AF038;
    velocity->z *= D_003AF038;
    velocity->y += -(0.011111112f * STEP * STEP);
    Copy((Vec3 *)&object->forward_10, velocity);
    Normalize((Vec3 *)&object->forward_10);
    Cross((Vec3 *)&object->side_00, (Vec3 *)&object->forward_10, (Vec3 *)&object->up_20);
    Normalize((Vec3 *)&object->side_00);
    Cross((Vec3 *)&object->up_20, (Vec3 *)&object->side_00, (Vec3 *)&object->forward_10);
    Add((Vec3 *)&object->position_30, velocity);
    Copy(&path.to, (Vec3 *)&object->position_30);
    AddScaled(&path.to, (Vec3 *)&object->forward_10, 0.1f);
    Subtract(&path.delta, &path.to, &path.from);
    hit = 0;
    if (func_117C10(&path, 0) != -1) {
        object->mode_45 = 2;
        object->flags_64 |= 0x400;
    } else {
        hit = TestHit(object, &path.from, &path.to);
    }
    if (!hit)
        MoveLink(link, GetRegionFlags(object));
}
