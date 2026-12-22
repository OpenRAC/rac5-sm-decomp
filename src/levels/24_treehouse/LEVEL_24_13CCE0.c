/* RAC5 role
 * Symbol: func_13CCE0
 * Name: Birdadactyl::activate
 * Kind: inferred
 * Subsystem: Moby classes / Birdadactyl
 * Confidence: high
 * Behavior: Rebases the stored path offset and fails when there is none. It
 *   gives the bird a velocity of length 3 in a random direction, a random spin
 *   flag, and a time between 2.8 and 6 seconds, and starts animation 0 at a
 *   random frame. The bird is placed at a random point of its path moved by
 *   one velocity step, the path index advances to the next point, and the
 *   position one forward axis ahead is stored.
 * Evidence: The worklist lists this address as the activate callback of the
 *   class Birdadactyl. func_077108 returns a length value of an animation
 *   entry and func_077238 is an accepted source that blends an animation entry
 *   into the pose at a given frame.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x13CCE0; one complete USA placement
 */

/* LEVEL_24.REL:0x13CCE0 */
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
    char pad_00[4];
    Vec4 *points;
    char pad_08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    Vec3 velocity;
    char pad_0C[4];
    float ahead_x;
    float ahead_z;
    float time;
    Path *path;
    char pad_20[4];
    int spin;
} BirdData;

typedef struct {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 pos;
    char pad_3C[9];
    unsigned char path_index;
    char pad_46[0x0E];
    BirdData *data;
} Bird;

extern int D_001D7A14;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_077108(Bird *bird, unsigned int index);
extern void func_077238(Bird *bird, float frame, unsigned int index);

static __inline__ int Relocate(int *offset)
{
    if (*offset == 0) {
        return 0;
    }
    *offset = D_001D7A14 + *offset;
    return 1;
}

static __inline__ int RandomBelow(int limit)
{
    return limit == 0 ? 0 : rand() % limit;
}

static __inline__ float RandomRange(float low, float high)
{
    float span = high - low;

    return span * ((float)rand() * 4.656612873077393e-10f) + low;
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.9258361651346992e-09f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radius = sqrtf(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

static __inline__ void Scale3(Vec3 *v, float scale)
{
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void AddTo3(Vec3 *dst, Vec3 *src)
{
    dst->x += src->x;
    dst->y += src->y;
    dst->z += src->z;
}

int func_13CCE0(Bird *bird)
{
    BirdData *data = bird->data;

    if (!Relocate((int *)&data->path)) {
        return 0;
    }
    RandomDirection(&data->velocity);
    Scale3(&data->velocity, 3.0f);
    data->spin = RandomBelow(2);
    data->time = RandomRange(2.799999952316284f, 6.000000476837158f);
    func_077238(bird, RandomRange(0.0f, func_077108(bird, 0)), 0);
    bird->path_index = RandomBelow(data->path->count - 1);
    bird->pos.x = data->path->points[bird->path_index].x;
    bird->pos.y = data->path->points[bird->path_index].y;
    bird->pos.z = data->path->points[bird->path_index].z;
    AddTo3(&bird->pos, &data->velocity);
    bird->path_index++;
    data->ahead_x = bird->pos.x + bird->forward.x;
    data->ahead_z = bird->pos.z + bird->forward.z;
    return 1;
}
