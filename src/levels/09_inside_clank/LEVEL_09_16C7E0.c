/* RAC5 role
 * Symbol: func_16C7E0
 * Name: GrindrailController::activate
 * Kind: recovered
 * Subsystem: Moby / Grindrail controller
 * Confidence: high
 * Behavior: Activates the controller of a grind rail. It returns 0 when the
 *   settings hold no path. Otherwise it stores the flat unit direction from
 *   the first to the last point of the path and multiplies the speed by one
 *   half, 1/30 and 60. When D_001DFF6C is set it merges the bounds of the path
 *   and of up to nineteen further paths and stores the center and the half
 *   size, enlarged by 5 on each axis, in the state. It returns 1.
 * Evidence: The class callback table names this function
 *   GrindrailController::activate. func_114448 is the accepted routine that
 *   merges two boxes, and func_015070 computes the bounds of one path. The
 *   angle computed with atan2f from the forward axis is not used. The meaning
 *   of D_001DFF6C is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x16C7E0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x16C7E0 */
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
    int pad_00;
    Vec4 *points;
    char pad_08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    Vec3 direction;
    int pad_0C;
    Path *path;
    float speed;
    Path *branches[19];
} Settings;

typedef struct {
    Vec3 center;
    Vec3 extent;
} State;

typedef struct {
    char pad_00[0x20];
    Vec4 forward;
    char pad_30[0x24];
    Settings *settings;
    State *state;
} Actor;

extern unsigned char D_001DFF6C;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void func_015070(Vec3 *low, Vec3 *high, const Path *path);
extern void func_114448(Vec3 *low, Vec3 *high, const Vec3 *first_low, const Vec3 *first_high, const Vec3 *second_low,
                        const Vec3 *second_high);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy4(Vec4 *to, const Vec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-7f)) {
        float length = Sqrt(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Grow(Vec3 *v, float amount)
{
    v->x += amount;
    v->y += amount;
    v->z += amount;
}

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void SetDirection(Settings *settings)
{
    Path *path = settings->path;
    int last = path->count - 1;

    settings->direction.x = path->points[last].x - path->points[0].x;
    settings->direction.y = path->points[last].y - path->points[0].y;
    settings->direction.z = path->points[last].z - path->points[0].z;
    settings->direction.y = 0.0f;
    Normalize(&settings->direction);
}

int func_16C7E0(Actor *actor)
{
    Settings *settings = actor->settings;
    State *state = actor->state;
    Vec4 forward;

    if (settings->path == 0) {
        return 0;
    }
    SetDirection(settings);
    settings->speed = settings->speed * 0.5f * (1.0f / 30.0f) * 60.0f;
    Copy4(&forward, &actor->forward);
    forward.y = 0.0f;
    atan2f(forward.z, forward.x);
    if (D_001DFF6C) {
        Vec3 low;
        Vec3 high;
        Path *path;
        int i;

        Set(&low, 2000.0f, 2000.0f, 2000.0f);
        Set(&high, -2000.0f, -2000.0f, -2000.0f);
        path = settings->path;
        for (i = 0;; i++) {
            if (path != 0 && path->count != 0) {
                Vec3 path_low;
                Vec3 path_high;

                func_015070(&path_low, &path_high, path);
                func_114448(&low, &high, &low, &high, &path_low, &path_high);
            }
            if (i == 19) {
                break;
            }
            path = settings->branches[i];
        }
        Set(&state->center, (low.x + high.x) * 0.5f, (low.y + high.y) * 0.5f, (low.z + high.z) * 0.5f);
        Subtract(&state->extent, &high, &state->center);
        Grow(&state->extent, 5.0f);
    }
    return 1;
}
