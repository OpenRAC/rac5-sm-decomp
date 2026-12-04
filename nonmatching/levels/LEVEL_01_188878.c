/* USA LEVEL_01.REL:0x188878, retained C attempt.
 * Initializes the boat route, basis, linked slots and region registration.
 * gnu-ee-trial-divpad / gnu-ee-trial, -O2 -G0.
 * Linked 1336 of 1380 bytes, 336 differing words, first at +0x4.
 * Reopen with a measured vector-copy and constructor ordering form that reproduces both sqrtf fallback sites.
 */
typedef struct Boat Boat;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short point_count;
} Route;

typedef struct {
    unsigned int links[8];
    unsigned int route;
    unsigned int extra;
    unsigned int targets[2];
    unsigned int required;
    unsigned char count_a, count_b;
} BoatConfig;

typedef struct {
    unsigned int next;
    char pad_04[0xA];
    unsigned char mode, wide;
    Boat *owner;
    unsigned int previous;
} Region;

typedef struct {
    Region region;
    Vec3 end;
    Vec3 step, velocity;
    int words_3C[4];
    unsigned char mode, field_4D, mask, field_4F, field_50, field_51;
} BoatState;

typedef struct {
    char pad_00[0xC];
    unsigned int options[3];
    char pad_18[0x1C];
} ModelPart;

typedef struct {
    char pad_00[4];
    ModelPart *parts;
    char pad_08[0x37];
    unsigned char variation;
} Model;

struct Boat {
    Vec4 right, up, forward, position;
    Model *model;
    unsigned char part;
    char pad_45[0xF];
    BoatConfig *config;
    BoatState *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} RegionPool;

extern unsigned int D_00206D94;
extern const Vec4 D_00217E88;
extern RegionPool D_0022F6F8[];
extern float sqrtf(float);
extern int func_081D90(void *, void *, void *);
extern void func_095570(RegionPool *, Region *, Vec4 *, Vec4 *, unsigned int);
extern int func_019478(int);

static inline int resolve_word(unsigned int *word)
{
    if (*word == 0)
        return 0;
    *word += D_00206D94;
    return 1;
}

static inline void resolve_target(unsigned int *word)
{
    unsigned int offset = *word;
    Boat *target;

    if (offset != 0) {
        target = (Boat *)(D_00206D94 + offset);
        *word = target->model != 0 ? (unsigned int)target : 0;
    }
}

static inline void normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.3841858e-07f)) {
        float inv = 1.0f / sqrtf(length);
        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

int func_188878(Boat *boat)
{
    BoatState *state = boat->state;
    BoatConfig *config = boat->config;
    Route *route;
    Vec4 *points;
    ModelPart *part;
    Vec4 lo, hi;
    unsigned int flags;
    unsigned int i;
    unsigned char count, index;
    int wide;

    state->step.x = 0.0f;
    state->step.z = 0.0f;
    state->step.y = 0.0f;
    state->velocity.x = 0.0f;
    state->velocity.z = 0.0f;
    state->velocity.y = 0.0f;
    state->mode = 2;
    state->field_51 = 0xFF;
    state->words_3C[0] = 0;
    state->words_3C[1] = 0;
    state->words_3C[2] = 0;
    state->field_4D = 0;
    state->mask = 0;
    state->field_4F = 0;
    state->field_50 = 0;
    state->words_3C[3] = 0;

    if (!resolve_word(&config->route))
        return 0;
    route = (Route *)config->route;
    if (route->point_count < 2 || !resolve_word(&config->required))
        return 0;

    points = route->points;
    boat->position.x = points[0].x;
    boat->position.y = points[0].y;
    boat->position.z = points[0].z;
    points = route->points;
    boat->forward.x = points[1].x - points[0].x;
    boat->forward.y = points[1].y - points[0].y;
    boat->forward.z = points[1].z - points[0].z;
    points = route->points;
    state->end.x = points[1].x;
    state->end.y = points[1].y;
    state->end.z = points[1].z;
    normalize(&boat->forward);

    boat->right.x = D_00217E88.y * boat->forward.z - D_00217E88.z * boat->forward.y;
    boat->right.y = D_00217E88.z * boat->forward.x - D_00217E88.x * boat->forward.z;
    boat->right.w = 0.0f;
    boat->right.z = D_00217E88.x * boat->forward.y - D_00217E88.y * boat->forward.x;
    normalize(&boat->right);

    boat->up.x = boat->forward.y * boat->right.z - boat->forward.z * boat->right.y;
    boat->up.y = boat->forward.z * boat->right.x - boat->forward.x * boat->right.z;
    boat->up.z = boat->forward.x * boat->right.y - boat->forward.y * boat->right.x;
    boat->up.w = 0.0f;

    resolve_word(&config->extra);
    for (i = 0; i < 2; ++i)
        resolve_target(&config->targets[i]);

    state->region.owner = boat;
    state->region.mode = 2;
    state->region.previous = 0;
    state->region.next = 0;
    part = &boat->model->parts[boat->part];
    flags = (boat->flags & 0x1420) | 1;
    if (part->options[0] != 0)
        flags |= 0x80;
    if (part->options[1] != 0)
        flags |= 0x100;
    if (part->options[2] != 0)
        flags |= 0x200;
    if (boat->model->variation == 1)
        flags |= 0x800;
    if (boat->flags & 8)
        flags |= 0x400;
    if (func_081D90(&lo, &hi, boat) != 0) {
        wide = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        state->region.wide = wide;
        func_095570(&D_0022F6F8[wide], &state->region, &lo, &hi, flags);
    }

    for (i = 0; i < 8; ++i)
        resolve_target(&config->links[i]);

    count = config->count_a + config->count_b;
    for (index = 0; index < count; ++index) {
        if (config->links[index] != 0 && func_019478(config->links[index]) != 0)
            state->mask |= 1u << (index & 31);
    }
    return 1;
}
