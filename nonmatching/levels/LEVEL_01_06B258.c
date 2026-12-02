/* USA LEVEL_01.REL:0x06B258, 1784-byte candidate.
 * Pinned GNU EE tools at -O2 -G0 link 1736 bytes at 16 reviewed placements.
 * First differing word +0x00. The ray paths recover the contact geometry
 * and the conditional use of the key. Retry with the original ray scratch
 * layout and verified point and hit records.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 across;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Transform;

typedef struct {
    char pad00[0x59C];
    Transform *animation;
} Actor;

typedef struct {
    char pad00[0x58];
    Actor **actor;
} Probe;

typedef struct {
    Vec3 local_point;
    float height_factor;
    float acceleration;
    float forward_speed;
    float threshold;
    float side_limit;
    float forward_limit;
    unsigned char flag24, flag25;
} Surface;

typedef struct Mover Mover;

extern float sqrtf(float);
extern void func_125E78(Vec3 *, Transform *, const Vec3 *);
extern int func_020CE0(float, float *, Mover *, Vec3 *, Vec3 *, int, int, int);
extern int func_06B950(int, float *, Mover *, float *, void *, Surface *, int);

static __inline__ void advance(Vec3 *out, const Vec3 *point,
                               const Vec3 *direction, float distance)
{
    out->x = point->x + direction->x * distance;
    out->y = point->y + direction->y * distance;
    out->z = point->z + direction->z * distance;
}

static __inline__ void contact(float out[3], const Vec3 *start,
                               const Vec3 *delta, float distance)
{
    out[0] = start->x + delta->x * distance;
    out[1] = start->y + delta->y * distance;
    out[2] = start->z + delta->z * distance;
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float dot(const Vec3 *a, const Vec3 *b)
{
    return (a->x * b->x + a->y * b->y) + a->z * b->z;
}

static __inline__ float normalize(Vec3 *v)
{
    float length = dot(v, v);

    if (length < 0.0000002384185791015625f)
        return 0.0f;
    length = sqrtf(length);
    {
        float scale = 1.0f / length;

        v->x *= scale;
        v->z *= scale;
        v->y *= scale;
    }
    return length;
}

struct Mover {
    float velocity[3];
    unsigned short flags;
    char pad0E[2];
    void *owner;
    int state;
};

int func_06B258(Probe *probe, const Transform *basis, int mode,
                 float *point, void *object, Surface *surface, int key)
{
    Transform *animation = (*probe->actor)->animation;
    Vec3 start, delta;
    float hit_point[3];
    Mover hit;
    float distance;

    if (mode != 0) {
        Vec3 side, facing;

        cross(&side, &basis->across.xyz, &animation->up.xyz);
        cross(&facing, &basis->forward.xyz, &side);

        start = basis->position.xyz;
        delta = basis->forward.xyz;

        if (0.0f <= dot(&basis->across.xyz, &facing) ||
            surface->side_limit < dot(&basis->forward.xyz, &side)) {
            delta.x = surface->side_limit * side.x + animation->up.xyz.x * surface->forward_limit;
            delta.y = surface->side_limit * side.y + animation->up.xyz.y * surface->forward_limit;
            delta.z = surface->side_limit * side.z + animation->up.xyz.z * surface->forward_limit;
        }

        if (!func_020CE0(15.0f, &distance, &hit, &start, &delta, 0x78, 0, 0))
            return 0;

        contact(hit_point, &start, &delta, distance);
        return func_06B950((int)probe, hit_point, &hit, point, object, surface, 0);
    } else {
        float height = surface->local_point.y * surface->height_factor;
        float time = sqrtf((height + height) / surface->acceleration);
        float vertical, forward, length;
        Vec3 end, next;

        func_125E78(&start, (*probe->actor)->animation, &surface->local_point);
        vertical = -height;
        forward = surface->forward_speed * time;
        delta.x = forward * basis->forward.xyz.x + basis->up.xyz.x * vertical;
        delta.y = forward * basis->forward.xyz.y + basis->up.xyz.y * vertical;
        delta.z = forward * basis->forward.xyz.z + basis->up.xyz.z * vertical;
        end.x = start.x + delta.x;
        end.y = start.y + delta.y;
        end.z = start.z + delta.z;

        length = normalize(&delta);
        if (func_020CE0(length, &distance, &hit, &start, &delta, 0x78, 0, 0)) {
            contact(hit_point, &start, &delta, distance);
            return func_06B950((int)probe, hit_point, &hit, point, object, surface, key);
        }

        time += time;
        forward = surface->forward_speed * time;
        vertical = (surface->acceleration * -0.5f) * (time * time);
        advance(&next, &start, &basis->up.xyz, vertical);
        advance(&next, &next, &basis->forward.xyz, forward);
        delta.x = next.x - end.x;
        delta.y = next.y - end.y;
        delta.z = next.z - end.z;
        length = normalize(&delta);
        if (!func_020CE0(length, &distance, &hit, &end, &delta, 0x78, 0, 0)) {
            delta.x = -basis->up.xyz.x;
            delta.y = -basis->up.xyz.y;
            delta.z = -basis->up.xyz.z;
            end = next;
            if (!func_020CE0(5.0f, &distance, &hit, &end, &delta, 0x78, 0, 0))
                return 0;
        }

        contact(hit_point, &end, &delta, distance);
        return func_06B950((int)probe, hit_point, &hit, point, object, surface, 0);
    }
}
