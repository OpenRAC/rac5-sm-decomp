/* RAC5 role
 * Symbol: func_18B3E8
 * Name: PullTowardPlayerOnPath
 * Kind: descriptive
 * Subsystem: Actors / Path movement
 * Confidence: medium
 * Behavior: Finds the point of the object's path that is nearest to the
 *   player and draws the object toward it with a damped, limited spring step
 *   whose speed is kept in the link record. It then turns the object toward a
 *   point one unit above the player, rebuilds its region flags and files its
 *   bounds in the small or large collision grid, or unlinks it when it has no
 *   bounds. Returns the distance to that point above the player, or zero when
 *   it is too small.
 * Evidence: func_015B60 is called with the path word of the follower record
 *   and the position at 0x30 of D_0024C650, which other level code uses as the
 *   player. The spring reads its three constants from D_00238768 and the frame
 *   time D_00203F1C. func_0141B0 receives the unit direction, and func_088610
 *   with func_09BC40 fill and insert the bounds in an entry of D_00246BF8.
 *   Which object uses it is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x18B3E8; one complete USA placement
 */

/* LEVEL_02.REL:0x18B3E8 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x1C];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct Link {
    struct Link *next;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char region;
    Object *owner;
    struct Link *previous;
    char pad_18[0xC];
    float turn[3];
    float speed;
} Link;

typedef struct {
    int path;
} Follower;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Class *class_40;
    unsigned char variant;
    char pad_45[0xF];
    Follower *follower;
    Link *link;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x30];
    Vec4 position;
} Player;

typedef struct {
    char bytes[0x68];
} Grid;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetup;

extern float D_00203F1C;
extern char D_0022CE08[];
extern char D_00238738[];
extern SpringSetup D_00238768;
extern Grid D_00246BF8[];
extern Player D_0024C650;

extern void func_0141B0(void *object, void *turn, Vec4 *direction, char *setup, char *up);
extern int func_015B60(Vec4 *out, int path, Vec4 *point, int *segment, float *fraction, int a, int b);
extern int func_088610(void *low, void *high, void *object);
extern void func_09BC40(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern float sqrtf(float x);

static __inline__ const int *MinRef(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ int Min(int a, int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    int steps = Min((int)(D_00203F1C * 59.998802f), 2);
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit) {
            *speed = limit;
        } else if (*speed < -limit) {
            *speed = -limit;
        }
        *value += *speed;
    }
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *v, const Vec4 *a, float scale)
{
    v->x += a->x * scale;
    v->y += a->y * scale;
    v->z += a->z * scale;
}

static __inline__ void ScaleTo(Vec4 *out, const Vec4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float Length(const Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(square);
}

static __inline__ float Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(square);
    inverse = 1.0f / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
    return length;
}

static __inline__ unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags >> bit) & 1;
}

static __inline__ unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants[object->variant];
    unsigned int flags = (object->flags & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static __inline__ void Unlink(Link *link)
{
    if (link->previous) {
        link->previous->next = link->next;
        if (link->next)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

static __inline__ int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Insert(Link *link, Vec4 *low, Vec4 *high, int region, unsigned int flags)
{
    Unlink(link);
    link->region = region;
    func_09BC40(&D_00246BF8[region], link, low, high, flags);
}

static __inline__ void UpdateLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_088610(&low, &high, link->owner))
        Insert(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        Unlink(link);
}

float func_18B3E8(Object *object)
{
    Follower *follower = object->follower;
    Link *link = object->link;
    Player *player = &D_0024C650;
    Vec4 nearest;
    Vec4 delta;
    Vec4 direction;
    int segment;
    float fraction;
    float distance;
    float reach;
    const Vec4 *target = &player->position;

    func_015B60(&nearest, follower->path, target, &segment, &fraction, 0, 0);
    Subtract(&delta, &nearest, &object->position);
    distance = Length(&delta);
    ScaleTo(&delta, &delta, 1.0f / distance);
    if (distance > 0.00001f) {
        float remaining = distance;

        Spring(&remaining, 0.0f, &link->speed, D_00238768.stiffness, D_00238768.damping, D_00238768.limit);
        AddScaled(&object->position, &delta, distance - remaining);
    }
    Subtract(&direction, target, &object->position);
    direction.y += 1.0f;
    reach = Normalize(&direction);
    if (reach > 0.00001f) {
        direction.w = 1.0f;
        func_0141B0(object, link->turn, &direction, D_00238738, D_0022CE08);
    }
    UpdateLink(link, GetRegionFlags(object) | 0x10);
    return reach;
}
