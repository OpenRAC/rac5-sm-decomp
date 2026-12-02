/*
 * LEVEL_05.REL [0x180658, 0x1808E4).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 616 of 652 bytes with 163 differing words. First
 * difference +0x0.
 * Reopen on cross-product result lifetime and the floating-point schedule before
 * normalization.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 position;
    float padding;
} Point;

typedef struct {
    unsigned char reserved_00[4];
    Point *points;
    unsigned char reserved_08[0xC];
    unsigned short type;
} Path;

typedef struct {
    unsigned int path;
    unsigned int first_anchor;
    unsigned int second_anchor;
} Links;

typedef struct {
    unsigned char reserved_00[0x54];
    Links *links;
    unsigned char reserved_58[0x1E];
    unsigned char draw_distance;
} LightTrail;

typedef struct {
    float x, z;
} Offset;

extern unsigned char *D_001F5E14;
extern Vec3 D_00206D88;
extern Offset D_00383630[];
extern Offset D_003836C8[];
extern float sqrtf(float value);

static __inline__ int rebase_live_actor(unsigned int *slot)
{
    unsigned char *target;

    if (*slot == 0)
        return 0;
    target = D_001F5E14 + *slot;
    if (*(void **)(target + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
}

static __inline__ Vec3 cross(Vec3 *left, Vec3 *right)
{
    Vec3 result;
    result.x = left->y * right->z - left->z * right->y;
    result.y = left->z * right->x - left->x * right->z;
    result.z = left->x * right->y - left->y * right->x;
    return result;
}

int func_180658(LightTrail *trail)
{
    Links *links = trail->links;
    Path *path;
    unsigned int i;

    if (links->path == 0)
        return 0;
    links->path = (unsigned int)(D_001F5E14 + links->path);
    if (!rebase_live_actor(&links->first_anchor))
        return 0;
    if (!rebase_live_actor(&links->second_anchor))
        return 0;
    path = (Path *)links->path;
    if (path->type != 20)
        return 0;

    trail->draw_distance = 50;
    for (i = 0; i < 19; ++i) {
        Point *points = path->points;
        Vec3 direction;
        Vec3 side;
        float squared;
        float inverse_length;
        float x, z;

        direction.x = points[i + 1].position.x - points[i].position.x;
        direction.y = points[i + 1].position.y - points[i].position.y;
        direction.z = points[i + 1].position.z - points[i].position.z;
        squared = direction.x * direction.x + direction.y * direction.y
                  + direction.z * direction.z;
        if (!(squared < 2.3841858e-07f)) {
            inverse_length = 1.0f / sqrtf(squared);
            direction.x *= inverse_length;
            direction.z *= inverse_length;
            direction.y *= inverse_length;
        }
        side = cross(&D_00206D88, &direction);
        x = side.x + side.x;
        z = side.z + side.z;
        D_00383630[i].x = x;
        D_00383630[i].z = z;
        D_003836C8[i].x = -x;
        D_003836C8[i].z = -z;
    }
    return 1;
}
