/* USA LEVEL_22:0x130E48. Updates one slot's progress on the course.
 * The recovery loop accepts distances at least as large as its current
 * candidate, starting at 40,000 squared, as in retail.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Point;
typedef struct {
    char pad00[4];
    Point *points;
    float *lengths;
    char pad0c[8];
    unsigned short count;
} Route;
typedef struct { char pad00[0x30]; Point position; } Rider;
typedef struct { Route *route; } Config;
typedef struct {
    char pad00[0x40];
    Rider *riders[4];
    char pad50[0x10];
    float progress[4];
    int segments[4];
    float fractions[4];
    unsigned char flags[4];
} State;
typedef struct { char pad00[0x54]; Config *config; State *state; } Obj;

extern int func_0133B0(void *, Route *, Vec3 *, int, float *, int *, float *);
extern float func_0FAA60(float *, float *, float *, float *);
extern float func_130DA8(Route *, int, float);

void func_130E48(Obj *obj, int index)
{
    State *state;
    Config *config;
    Rider **rider;
    Point projected;
    float limit = 40000.0f;
    float fraction = 0.0f;
    float current, previous;
    int segment = 0;

    index = (unsigned char)index;
    if (index > 3)
        return;
    state = obj->state;
    config = obj->config;
    rider = &state->riders[index];
    if (!func_0133B0(&projected, config->route, &(*rider)->position.xyz,
                     0, &limit, &segment, &fraction))
        return;
    if (segment == 0 && state->flags[index] != 0) {
        float lo = 0.0f;
        float hi = 1.0f;
        float value;
        const float *clamp;
        segment = config->route->count - 1;
        value = func_0FAA60(&projected.xyz.x, &config->route->points[segment].xyz.x,
                            &config->route->points[0].xyz.x, &(*rider)->position.xyz.x);
        clamp = &lo;
        if (!(value < 0.0f))
            clamp = 1.0f < value ? &hi : &value;
        fraction = *clamp;
    }

    current = func_130DA8(config->route, segment, fraction);
    previous = state->progress[index];
    if (0.0f < previous && 100.0f < __builtin_fabsf(current - previous)
            && 100.0f < __builtin_fabsf(current + *(float *)((char *)state + 0xa0) - previous)
            && 100.0f < __builtin_fabsf(current - previous - *(float *)((char *)state + 0xa0))) {
        float distance = 40000.0f;
        float best_fraction = 0.0f;
        int best = -1;
        int i;

        for (i = -2; i <= 4; ++i) {
            Route *route = config->route;
            int at = state->segments[index] + i;
            float f = func_0FAA60(&projected.xyz.x, &route->points[at].xyz.x,
                         &route->points[(at + 1) % route->count].xyz.x, &(*rider)->position.xyz.x);
            if (0.0f <= f && f <= 1.0f) {
                float x = (*rider)->position.xyz.x - projected.xyz.x;
                float y = (*rider)->position.xyz.y - projected.xyz.y;
                float z = (*rider)->position.xyz.z - projected.xyz.z;
                float d = x * x + y * y + z * z;
                if (!(d < distance)) {
                    distance = d;
                    best = at;
                    best_fraction = f;
                }
            }
        }
        if (best != -1) {
            segment = best;
            fraction = best_fraction;
        }
        current = func_130DA8(config->route, segment, fraction);
    }
    state->progress[index] = current;
    state->segments[index] = segment;
    state->fractions[index] = fraction;
}

/* Local comparison with pinned.
 * LEVEL_22 840/852 bytes, 212 differing words, first at +0x4.
 * LEVEL_23 840/852 bytes, 212 differing words, first at +0x4.
 * Reopening condition
 * Audit the search clamp ordering and 0133B0 output type, then test the loop
 * using the accepted 130DA8 search-control idiom.
 */
