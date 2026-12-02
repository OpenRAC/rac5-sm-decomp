/* USA LEVEL_01.REL:0x18F7D0. 1424 of 1576 bytes, 389 differing words starting at +0x00 with gnu-ee-trial-divpad.
 * Revisit the prior-position lifetime and recover the named sqrtf sites.
 */
typedef struct { float x, y, z, w; } Point;

typedef struct {
    char reserved[4];
    Point *points;
} Path;

typedef struct Actor Actor;
typedef struct {
    char reserved[0x58];
    struct {
        Actor *actor;
        char reserved[0x18];
    } neighbors[12];
} Bucket;

typedef struct {
    float x, z;
    char reserved[0x64 - 8];
    Bucket *bucket[11];
    Path *path;
} Walker;

typedef struct {
    char reserved[0x4F8];
    unsigned char path_index;
    unsigned char pending;
    char reserved_4fa[2];
    unsigned char state;
} State;

struct Actor {
    char reserved[0x30];
    Point pos;
    char reserved_40[5];
    unsigned char mode;
    char reserved_46[0x54 - 0x46];
    Walker *walker;
    State *state;
};

extern float sqrtf(float x);
extern void func_0320E0(Walker *walker, Point *point, Point *origin);
extern int func_031F80(Walker *walker, Point *point, Point *origin);
extern int func_032848(Walker *walker, Point *point);
extern int func_18EFC0(Actor *actor);
extern void func_18EBB0(Actor *actor, unsigned int mode, unsigned int state);

static __inline__ float SquareLength(float x, float z)
{
    return x * x + z * z;
}

int func_18F7D0(Actor *actor)
{
    State *state = actor->state;
    Walker *walker = actor->walker;
    Bucket *bucket;
    Point route;
    Point *visited[12];
    unsigned int count = 0;
    unsigned char i;
    int first = 1;
    float dx, dz, length2, scale;

    if (state->path_index >= 11)
        return 0;
    bucket = walker->bucket[state->path_index];
    if (bucket == 0)
        return 0;

    route.x = walker->path->points[state->path_index].x;
    route.y = walker->path->points[state->path_index].y;
    route.z = walker->path->points[state->path_index].z;
    route.w = 1.0f;
    func_0320E0(walker, &route, &actor->pos);

    dx = walker->x - actor->pos.x;
    dz = walker->z - actor->pos.z;
    length2 = SquareLength(dx, dz);
    (void)sqrtf(length2);
    if (!(length2 < 2.384185791015625e-7f)) {
        scale = 1.0f / sqrtf(length2);
        dx *= scale;
        dz *= scale;
    }

    for (i = 0; i < 12; i++) {
        Actor *other = bucket->neighbors[i].actor;
        float x, z, distance2, projection, distance, plane_x, plane_z;
        float normal_x, normal_z;
        Point proposed, fallback;
        unsigned int prev;

        if (other == 0)
            continue;
        x = other->pos.x - actor->pos.x;
        z = other->pos.z - actor->pos.z;
        distance2 = SquareLength(x, z);
        if (distance2 >= 2.25f)
            continue;
        projection = (x * dx + z * dz) / sqrtf(distance2);
        if (__builtin_fabsf(projection) <= 0.00001f)
            continue;

        if (first &&
            SquareLength(other->pos.x - *(float *)((char *)walker + 8),
                         other->pos.z - *(float *)((char *)walker + 12)) < 2.25f) {
            int result;

            state->state = 0;
            state->pending = 0;
            result = func_18EFC0(actor);
            func_18EBB0(actor, actor->mode, (unsigned int)result & 0xFF);
            return 0;
        }

        visited[count++] = &other->pos;
        first = 0;
        plane_x = actor->pos.x + dx * projection;
        plane_z = actor->pos.z + dz * projection;
        normal_x = plane_x - other->pos.x;
        normal_z = plane_z - other->pos.z;
        distance = sqrtf(SquareLength(normal_x, normal_z));
        proposed.x = plane_x;
        proposed.y = 0.0f;
        proposed.z = plane_z;
        proposed.w = 1.0f;

        if (__builtin_fabsf(distance) <= 0.00001f) {
            normal_x = dz;
            normal_z = -dx;
            proposed.x += normal_x * 1.5f;
            proposed.z += normal_z * 1.5f;
        } else {
            scale = 1.0f / distance;
            normal_x *= scale;
            normal_z *= scale;
            proposed.z += normal_z * (1.5f - distance);
            proposed.x += normal_x * (1.5f - distance);
        }

        if (!func_032848(walker, &proposed)) {
            fallback.x = plane_x + normal_x * -1.5f;
            fallback.z = plane_z + normal_z * -1.5f;
            if (func_032848(walker, &fallback)) {
                proposed.x = fallback.x;
                proposed.z = fallback.z;
            }
        } else {
            for (prev = 0; prev < count - 1; prev++) {
                if (SquareLength(visited[prev]->x - proposed.x,
                                 visited[prev]->z - proposed.z) < 2.25f) {
                    fallback.x = plane_x + normal_x * -1.5f;
                    fallback.z = plane_z + normal_z * -1.5f;
                    if (func_032848(walker, &fallback)) {
                        proposed.x = fallback.x;
                        proposed.z = fallback.z;
                    }
                    break;
                }
            }
        }

        func_031F80(walker, &proposed, &actor->pos);
        dx = walker->x - actor->pos.x;
        dz = walker->z - actor->pos.z;
        length2 = SquareLength(dx, dz);
        if (length2 < 2.384185791015625e-7f) {
            scale = 1.0f / sqrtf(length2);
            dx *= scale;
            dz *= scale;
        }
    }
    return count != 0;
}
