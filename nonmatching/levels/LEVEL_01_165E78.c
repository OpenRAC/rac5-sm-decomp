/* USA LEVEL_01.REL:0x165E78, retained C attempt.
 * Relocates the Dropship routes and builds its initial basis from the first two waypoints.
 * gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * Linked 740 of 852 bytes, 210 differing words, first at +0x0.
 * Reopen with a measured vector-copy form and the original sqrtf fallback sites.
 */
typedef struct Dropship Dropship;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0x0E];
    unsigned char kind;
} Path;

typedef struct {
    char pad_00[0xA0];
    float range;
    char pad_A4[0x0C];
    unsigned int begin_path;
    unsigned int end_path;
    unsigned int extra_path;
} DropshipConfig;

typedef struct {
    char pad_00[0xDC];
    void (*update)(Dropship *);
} DropshipCallbacks;

struct Dropship {
    Vec4 right, up, forward, position;
    char pad_40[8];
    DropshipCallbacks *callbacks;
    char pad_4C[8];
    DropshipConfig *config;
    char pad_58[0x0C];
    unsigned int flags;
    char pad_68[8];
    float speed;
};

extern unsigned int D_00206D94;
extern void func_168080(Dropship *);
extern float sqrtf(float);

static inline int resolve_path(unsigned int *slot)
{
    if (*slot == 0)
        return 0;
    *slot += D_00206D94;
    return 1;
}

static inline void normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.3841858e-07f)) {
        float inverse = 1.0f / sqrtf(len);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

int func_165E78(Dropship *ship)
{
    DropshipConfig *config = ship->config;
    Vec4 *points;
    Path *path;

    ship->callbacks->update = func_168080;
    if (!resolve_path(&config->begin_path))
        return 0;
    path = (Path *)config->begin_path;
    if (path->kind == 0 || !resolve_path(&config->end_path))
        return 0;
    resolve_path(&config->extra_path);
    config->range += config->range;

    points = ((Path *)config->begin_path)->points;
    ship->position.x = points[0].x;
    ship->position.y = points[0].y;
    ship->position.z = points[0].z;
    ship->forward.x = points[1].x - ship->position.x;
    ship->forward.y = points[1].y - ship->position.y;
    ship->forward.z = points[1].z - ship->position.z;
    normalize(&ship->forward);

    ship->right.x = ship->up.y * ship->forward.z - ship->up.z * ship->forward.y;
    ship->right.y = ship->up.z * ship->forward.x - ship->up.x * ship->forward.z;
    ship->right.w = 0.0f;
    ship->right.z = ship->up.x * ship->forward.y - ship->up.y * ship->forward.x;
    normalize(&ship->right);

    ship->up.x = ship->forward.y * ship->right.z - ship->forward.z * ship->right.y;
    ship->up.y = ship->forward.z * ship->right.x - ship->forward.x * ship->right.z;
    ship->up.z = ship->forward.x * ship->right.y - ship->forward.y * ship->right.x;
    ship->speed = 0.0f;
    ship->up.w = 0.0f;
    ship->flags |= 0x20;
    return 1;
}
