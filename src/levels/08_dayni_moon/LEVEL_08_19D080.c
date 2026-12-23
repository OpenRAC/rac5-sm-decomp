/* RAC5 role
 * Symbol: func_19D080
 * Name: PickSideTarget
 * Kind: descriptive
 * Subsystem: Enemy AI / Movement
 * Confidence: medium
 * Behavior: Chooses a point beside an actor as its next movement target and
 *   returns 1, or 0 when no side is free. The side is given, or picked at
 *   random when the argument is 0. The point lies 5 to 8 units to that side,
 *   seen from the line to the player. A ray from the actor to the point
 *   shortens the distance when something is in the way, and a second ray from
 *   the player to the point must be free. When a side fails and the choice was
 *   random, the function calls itself once with the other side.
 * Evidence: func_01AC70 returns the player position, func_021658 tests a ray
 *   against the collision mesh and gives the distance of the hit, func_12AD28
 *   builds the ray from two points, and func_0312C8 and func_08C908 clamp the
 *   point to the area of the actor. The callers of the class pass 0 as side.
 *   What the bit 8 of the info flags hides from the test is only inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19D080; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19D080 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
} Ray;

typedef struct {
    char pad_00[4];
    Vec3 *position;
} Anchor;

typedef struct {
    float target_x;
    float target_z;
    char pad_08[0x34];
    Anchor *anchor;
    char pad_40[0xC];
    void *volume;
} Settings;

typedef struct {
    char pad_00[0xC];
    unsigned short flags;
} Info;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x18];
    Settings *settings;
    Info *info;
} Actor;

typedef struct {
    char pad_00[0x20];
} Contact;

extern Vec3 D_00261B08;

extern int rand(void);
extern float sqrtf(float x);
extern void func_01AC70(Vec4 *position);
extern int func_021658(float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, float distance, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern int func_0312C8(Settings *settings, Vec3 *position, int flag);
extern int func_08C908(void *volume, Vec3 *position);
extern void func_12AD28(const Vec3 *from, const Vec3 *to, Ray *ray);

static __inline__ float Sqrt(float x)
{
    x = sqrtf(x);
    return x;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static __inline__ int RandomBit(void)
{
    int bit = rand() >> 30;

    return bit != 0;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetFlatLength(Vec3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 2.384185791015625e-7f)
        return;
    scale = length / Sqrt(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

int func_19D080(Actor *actor, int side)
{
    Settings *settings = actor->settings;
    Info *info = actor->info;
    Vec4 player;
    Vec3 origin;
    Vec3 delta;
    Vec3 offset;
    Ray ray;
    Contact contact;
    Vec3 direction;
    float hit[4];
    float length;
    float radius;
    int left;

    func_01AC70(&player);
    if (settings->anchor)
        Copy(&origin, settings->anchor->position);
    else
        Copy(&origin, &actor->position);
    delta.x = player.x - origin.x;
    delta.y = player.y - origin.y;
    delta.z = player.z - origin.z;
    if (side == 0)
        left = RandomBit();
    else
        left = side == 1;
    offset.x = delta.y * D_00261B08.z - delta.z * D_00261B08.y;
    offset.y = 0.0f;
    offset.z = delta.x * D_00261B08.y - delta.y * D_00261B08.x;
    if (!left) {
        offset.x = -offset.x;
        offset.z = -offset.z;
    }
    radius = RandomRange(5.0f, 8.0f);
    SetFlatLength(&offset, radius);
    Add(&offset, &origin, &offset);
    func_12AD28(&actor->position, &offset, &ray);
    ray.delta.y = 0.0f;
    ray.from.y = ray.to.y = ray.to.y + 0.5f;
    Copy(&direction, &ray.delta);
    length = Length(&ray.delta);
    Scale(&direction, 1.0f / length);
    info->flags |= 8;
    if (func_021658(hit, &contact, &ray.from, &direction, length, 0x828, 0, 0)) {
        float reach = hit[0] - 1.5f;

        if (reach > 5.0f) {
            if (side == 0)
                return func_19D080(actor, left ? 2 : 1);
            return 0;
        }
        SetFlatLength(&ray.delta, reach);
        Add(&ray.to, &ray.from, &ray.delta);
    }
    ray.from.x = player.x;
    ray.from.y = player.y + 0.5f;
    ray.from.z = player.z;
    ray.delta.x = ray.to.x - player.x;
    ray.delta.y = 0.0f;
    ray.delta.z = ray.to.z - player.z;
    length = Length(&ray.delta);
    Scale(&direction, 1.0f / length);
    if (func_021658(hit, &contact, &ray.from, &direction, length, 0x828, 0, 0)) {
        if (side == 0)
            return func_19D080(actor, left ? 2 : 1);
        return 0;
    }
    info->flags &= ~8;
    func_0312C8(settings, &ray.to, 0);
    if (settings->volume)
        func_08C908(settings->volume, &ray.to);
    settings->target_x = ray.to.x;
    settings->target_z = ray.to.z;
    return 1;
}
