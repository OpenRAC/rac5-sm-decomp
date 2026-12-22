/* RAC5 role
 * Symbol: func_16AEA0
 * Name: MoveTowardGoal
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Springs the stored speed of an object toward a wanted speed,
 *   asks for the current goal point and moves the object along the straight
 *   line to it by that speed. The new position is passed to an attached
 *   emitter when there is one and to the turning helper, then stored, and the
 *   bounds of the object are filed again in the collision grid. It returns 1
 *   when the object is at the goal already or ends within a squared distance
 *   of 0.1, and 0 otherwise. The last argument is not read.
 * Evidence: func_16BC90 writes the goal, func_16B780 turns the object toward
 *   the new position with the settings passed as second argument, and
 *   func_1B5688 receives the position for the attached object. D_0020F288
 *   holds stiffness, damping and limit, D_001DE61C is the frame time scaled by
 *   59.9988. func_07F460 gives the bounds and func_092C68 inserts the link in
 *   one of the two grids of D_0021B3F8.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x16AEA0; one complete USA placement
 */

/* LEVEL_05.REL:0x16AEA0 */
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
    char pad_00[0x18];
    void *attached;
    float speed;
    float acceleration;
} Mover;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Class *class_40;
    unsigned char variant;
    char pad_45[0xF];
    Mover *mover;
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

extern float D_001DE61C;
extern SpringSetup D_0020F288;
extern Grid D_0021B3F8[];

extern void func_16BC90(Object *object, Vec4 *goal);
extern int func_1B5688(void *attached, Vec4 *position);
extern float func_16B780(Object *object, const Vec4 *position, const float *spring);
extern int func_07F460(void *low, void *high, void *object);
extern void func_092C68(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);
extern float sqrtf(float x);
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
    int steps = Min((int)(D_001DE61C * 59.998802f), 2);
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

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ int IsNear(float x, float tolerance)
{
    return fabsf(x) <= tolerance;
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
    func_092C68(&D_0021B3F8[region], link, low, high, flags);
}

static __inline__ void UpdateLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_07F460(&low, &high, link->owner))
        Insert(link, &low, &high, SelectGrid(high.x - low.x, high.z - low.z), flags);
    else
        Unlink(link);
}

int func_16AEA0(Object *object, void *context, float speed, float range)
{
    Mover *mover = object->mover;
    Link *link = object->link;
    Vec4 delta;
    Vec4 goal;
    Vec4 next;
    float distance;
    unsigned char arrived;

    Spring(&mover->speed, speed, &mover->acceleration, D_0020F288.stiffness, D_0020F288.damping, D_0020F288.limit);
    func_16BC90(object, &goal);
    Subtract(&delta, &goal, &object->position);
    distance = Length(&delta);
    arrived = IsNear(distance, 0.00001f);
    if (arrived)
        return 1;
    AddScaled(&next, &object->position, &delta, mover->speed / distance);
    if (mover->attached)
        func_1B5688(mover->attached, &next);
    func_16B780(object, &next, context);
    Copy(&object->position, &next);
    UpdateLink(link, GetRegionFlags(object) | 0x1010);
    return DistanceSquared(&goal, &object->position) <= 0.1f;
}
