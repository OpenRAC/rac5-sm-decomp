/* RAC5 role
 * Symbol: func_136088
 * Name: CollectPathPairPoints
 * Kind: descriptive
 * Subsystem: Skyboard / Path following
 * Confidence: medium
 * Behavior: For each of up to four paths of a configuration it finds the
 *   point nearest to the state's position within a reach, then a second point
 *   a lead distance further along the path. For every pair of paths found it
 *   takes the point of the segment between the two nearest points that is
 *   closest to the position, stores the lead points blended with the same
 *   clamped fraction, marks the entry valid and stores as weight the inverse
 *   of the distance, or 10000 when the distance is zero. It always returns 1.
 * Evidence: func_0146C0 fills a distance, an index and a fraction for a
 *   query point, func_136430 advances along the path by a distance, and
 *   func_111C20 returns the fraction on a segment. The caller at 0x10EC08 uses
 *   it when the state mode is neither of two other values; how the weights are
 *   used is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x136088; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x136088 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Path Path;

typedef struct {
    char pad00[0x10];
    Path *paths[4];
    float lead;
    float reach;
} Config;

typedef struct {
    Vec3 points[7];
    Vec3 position;
    float weights[9];
    unsigned char valid[16];
} State;

typedef struct {
    char pad00[0x54];
    Config *config;
    State *state;
} Obj;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int func_0146C0(Vec3 *out, Path *path, Vec3 *query, Vec3 *dir, float *distance, int *index, float *t);
extern int func_136430(Vec3 *out, Path *path, int *index, float *t, int wrap, float distance);
extern float func_111C20(Vec3 *out, Vec3 *a, Vec3 *b, Vec3 *point);

static inline float ClampTo(float t, float limit)
{
    float s = t + fabsf(t);

    return (s + limit - fabsf(limit - s)) * 0.25f;
}

static inline float Clamp01(float t)
{
    return ClampTo(t, 2.0f);
}

static inline void Lerp(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    float s = 1.0f - t;

    d->x = a->x * s + b->x * t;
    d->y = a->y * s + b->y * t;
    d->z = a->z * s + b->z * t;
}

static inline float Distance(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    float d = x * x + y * y + z * z;

    return sqrtf(d);
}

int func_136088(Obj *obj)
{
    Config *config = obj->config;
    State *state = obj->state;
    Vec3 nearest[4];
    Vec3 leading[4];
    Vec3 near;
    float distance;
    int index;
    float t;
    float s;
    float len;
    unsigned char i;
    unsigned char j;
    unsigned char count = 0;
    unsigned char k = 0;
    Path **paths = config->paths;

    for (i = 0; i < 4; i++) {
        Path **path = &paths[i];

        if (*path) {
            distance = config->reach;
            if (func_0146C0(&nearest[count], *path, &state->position, 0, &distance, &index, &t)) {
                if (func_136430(&leading[count], *path, &index, &t, 0, config->lead))
                    count++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        for (j = i + 1; j < count; j++) {
            s = func_111C20(&near, &nearest[i], &nearest[j], &state->position);
            Lerp(&near, &nearest[i], &nearest[j], s);
            Lerp(&state->points[k], &leading[i], &leading[j], Clamp01(s));
            state->valid[k] = 1;
            len = Distance(&state->position, &near);
            if (len > 0.0f)
                state->weights[k] = 1.0f / len;
            else
                state->weights[k] = 10000.0f;
            k++;
        }
    }
    return 1;
}
