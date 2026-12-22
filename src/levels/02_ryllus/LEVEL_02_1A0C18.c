/* RAC5 role
 * Symbol: func_1A0C18
 * Name: UpdateLiftPlatform
 * Kind: descriptive
 * Subsystem: Moving platforms / Lift
 * Confidence: high
 * Behavior: Moves a platform toward a target height that drops by 0.725
 *   units over the platform's duration as the time argument grows. A damped
 *   spring with a speed limit runs at most two steps per frame. The platform's
 *   bounds are filed again in the collision grid and the height change is
 *   added to every rider, or to the player's stored height when the rider is
 *   the player's object. It returns 1 when the platform is within 0.01 units
 *   of the lowered position and 0 otherwise.
 * Evidence: D_0023A8B8 holds stiffness, damping and speed limit as their use
 *   in the step shows, and D_00203F1C is the frame time scaled by 59.9988.
 *   func_088610 gives the bounds and func_09BC40 inserts the link in one of
 *   two grids of D_00246BF8 chosen by size. func_1A1220 runs while the
 *   platform moves (it starts a sound) and func_1A1280 when it is still. The
 *   object behind the platform is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A0C18; one complete USA placement
 */

/* LEVEL_02.REL:0x1A0C18 */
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
} Link;

typedef struct {
    char pad_00[4];
    float duration;
    float velocity;
    float base;
    Object *riders[4];
    unsigned int rider_count;
} Lift;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Class *class_40;
    unsigned char variant;
    char pad_45[0xF];
    Lift *lift;
    Link *link;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char bytes[0x68];
} Grid;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSetup;

typedef struct {
    char pad_000[0x59C];
    Object *actor;
    char pad_5A0[0x508];
    float height;
} Player;

extern float D_00203F1C;
extern SpringSetup D_0023A8B8;
extern Grid D_00246BF8[];
extern Player D_0024C650;

extern int func_088610(void *low, void *high, void *object);
extern void func_09BC40(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1A1220(Object *object);
extern void func_1A1280(Object *object);
extern float fabsf(float x);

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

static __inline__ int IsNear(float x, float tolerance)
{
    return fabsf(x) <= tolerance;
}

int func_1A0C18(Object *object, float time)
{
    Lift *lift = object->lift;
    Link *link = object->link;
    float lowered = lift->base + -0.725f;
    float moved = object->position.y;
    unsigned char still;
    unsigned int i;

    Spring(&object->position.y, lift->base - 0.725f / lift->duration * time, &lift->velocity,
           D_0023A8B8.stiffness, D_0023A8B8.damping, D_0023A8B8.limit);
    UpdateLink(link, GetRegionFlags(object));
    moved = object->position.y - moved;
    still = IsNear(moved, 0.00001f);
    if (still)
        func_1A1280(object);
    else
        func_1A1220(object);
    for (i = 0; i < lift->rider_count; i++) {
        if (lift->riders[i] != D_0024C650.actor)
            lift->riders[i]->position.y += moved;
        else
            D_0024C650.height += moved;
    }
    return IsNear(object->position.y - lowered, 0.01f);
}
