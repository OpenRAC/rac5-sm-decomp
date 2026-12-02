/* USA LEVEL_24.REL:0x13D000.
 * 952 bytes. The pinned route emits 872 bytes with its first difference at
 * entry. The update leaves nonzero reverse-path indices alone even after
 * a step. Reopen with a reviewed callback contract and vector source form.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    const Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x10];
    float x, z, speed;
    const Path *path;
    char pad20[4];
    int forward;
} Motion;

typedef struct {
    Vec4 right, up, forward, position;
    char pad40[5];
    unsigned char point;
    char pad46[0xE];
    Motion *motion;
    char pad58[0xC];
    unsigned int flags;
} Bird;

extern void func_0189C8(float *position);
extern float sqrtf(float x);

static __inline__ float squared_length(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void normalize(Vec4 *v)
{
    float square = squared_length(v);

    if (!(square < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_13D000(float dt, Bird *bird)
{
    float player_position[4];
    Vec4 to_player;
    float dx, dz, distance, step;
    Vec4 aim;
    Motion *motion = bird->motion;

    func_0189C8(player_position);
    to_player.x = player_position[0] - bird->position.x;
    to_player.y = player_position[1] - bird->position.y;
    to_player.z = player_position[2] - bird->position.z;
    if (4900.0f <= squared_length(&to_player)) {
        if (!(bird->flags & 0x20))
            bird->flags |= 0x20;
        return;
    }
    if (bird->flags & 0x20)
        bird->flags &= ~0x20u;

    dx = motion->path->points[bird->point].x - motion->x;
    dz = motion->path->points[bird->point].z - motion->z;
    distance = sqrtf(dx * dx + dz * dz);
    if (distance <= 0.0001f)
        return;
    step = (motion->speed * dt * 1.1f) / distance;
    motion->x += dx * step;
    motion->z += dz * step;
    if (distance <= 1.0f) {
        if (motion->forward) {
            ++bird->point;
            if (bird->point == motion->path->count)
                bird->point = 0;
        } else if (bird->point == 0) {
            /* Retail wraps at zero and leaves other reverse indices alone. */
            bird->point = motion->path->count - 1;
        }
    }

    aim.x = motion->x - bird->position.x;
    aim.y = 0.0f;
    aim.z = motion->z - bird->position.z;
    aim.w = 0.0f;
    bird->forward.x = aim.x;
    bird->forward.y = aim.y;
    bird->forward.z = aim.z;
    bird->forward.w = aim.w;
    normalize(&bird->forward);
    cross(&bird->right, &bird->up, &bird->forward);
    step = motion->speed * dt;
    bird->position.x += bird->forward.x * step;
    bird->position.y += bird->forward.y * step;
    bird->position.z += bird->forward.z * step;
}
