/* USA LEVEL_24:0x13CCE0. Initializes the state from a relocated path,
 * chooses a random displacement, and advances the selected waypoint.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 pos;
    float w;
} Waypoint;

typedef struct {
    char pad00[4];
    Waypoint *points;
    char pad08[0xc];
    unsigned short count;
} Path;

typedef struct {
    Vec3 offset;
    float pad0c;
    float target_x, target_z;
    float rate;
    union {
        unsigned int offset;
        Path *path;
    } route;
    char pad20[4];
    int variation;
} State;

typedef struct Obj Obj;
struct Obj {
    char pad00[0x20];
    Vec3 direction;
    char pad2c[4];
    Vec3 position;
    char pad3c[9];
    unsigned char waypoint;
    char pad46[0xe];
    State *state;
};

extern int D_001D7A14;
extern int rand(void);
extern float cosf(float);
extern float func_077108(Obj *, unsigned int);
extern void func_077238(Obj *, float, unsigned int);

int func_13CCE0(Obj *obj)
{
    State *state = obj->state;
    unsigned int offset = state->route.offset;
    int present;

    if (offset != 0) {
        present = 1;
        state->route.path = (Path *)(D_001D7A14 + offset);
    } else {
        present = 0;
    }
    if (present) {
        float angle, x, y, planar, duration;
        int count;
        state->offset.z = (float)rand() * 0x1p-30f - 1.0f;
        angle = (float)rand() * 2.925836239e-9f - 3.141592741f;
        x = cosf(angle);
        y = __builtin_sqrtf(1.0f - x * x);
        if (angle < 0.0f)
            y = -y;
        planar = __builtin_sqrtf(1.0f - state->offset.z * state->offset.z);

        state->offset.y = (y * planar) * 3.0f;
        state->offset.z *= 3.0f;
        state->offset.x = (x * planar) * 3.0f;
        state->variation = rand() % 2;
        state->rate = (float)rand() * 0x1p-31f * 3.200000524520874f + 2.799999952f;
        duration = func_077108(obj, 0);
        func_077238(obj, (duration - 0.0f) * ((float)rand() * 0x1p-31f) + 0.0f, 0);

        count = state->route.path->count - 1;
        if (count != 0)
            obj->waypoint = (unsigned char)(rand() % count);
        else
            obj->waypoint = 0;

        obj->position.x = state->route.path->points[obj->waypoint].pos.x;
        obj->position.y = state->route.path->points[obj->waypoint].pos.y;
        obj->position.z = state->route.path->points[obj->waypoint].pos.z;
        obj->position.x += state->offset.x;
        obj->position.y += state->offset.y;
        obj->position.z += state->offset.z;
        ++obj->waypoint;
        state->target_x = obj->position.x + obj->direction.x;
        state->target_z = obj->position.z + obj->direction.z;
        return 1;
    }
    return 0;
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_24 780/780 bytes, 120 differing words, first at +0x4.
 * Reopening condition
 * Find the callback registration and dispatcher before retrying signed
 * random-offset code and sqrtf/rand site scheduling.
 */
