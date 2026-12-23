/* RAC5 role
 * Symbol: func_1809F0
 * Name: DrawLightTrail
 * Kind: descriptive
 * Subsystem: Light trail
 * Confidence: high
 * Behavior: Draw callback of the light trail. It draws as many ghosts as the
 *   counter of the trail says. Each ghost lies 0.005 further back on the path
 *   than the one before and its color goes from solid red toward transparent
 *   white. The place on the path is interpolated between two points, or is the
 *   last point when the time has reached 1, and a sprite of half width 1 is
 *   drawn on both borders of the path at the height of the first point.
 *   Returns nothing.
 * Evidence: The update function of Lvl05LightTrail at LEVEL_05:0x1808F0
 *   queues this address with the trail as its context, steps the counter up to
 *   20 and moves the time from 0 to 1. The activation function at
 *   LEVEL_05:0x180658 fills the border tables D_00383630 and D_003836C8 with
 *   one pair for each of the 19 segments. func_11CC58 mixes two colors and
 *   func_097E20 draws a sprite with a texture setup.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1809F0; one complete USA placement
 */

/* LEVEL_05.REL:0x1809F0 */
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
} Point;

typedef struct {
    float x;
    float z;
} Border;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
} Resources;

typedef struct {
    char pad00[0x46];
    unsigned char ghosts;
    char pad47[0xD];
    Resources *resources;
    char pad58[0x18];
    float time;
} Trail;

typedef struct Context Context;

extern unsigned int D_001F770C;
extern Border D_00383630[];
extern Border D_003836C8[];

extern void func_097E20(Context *context, const Vec3 *position, unsigned int texture, float half_width, float half_height, unsigned int color, int depth_bias);
extern unsigned int func_11CC58(unsigned int a, unsigned int b, float t);
extern unsigned int func_1DA670(float value);

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline void Sub(Border *out, const Point *a, const Point *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void AddScaled(Border *out, const Point *a, const Border *b, float k)
{
    out->x = a->x + b->x * k;
    out->z = a->z + b->z * k;
}

static inline void PlaceAtPoint(Vec3 *out, const Point *point, const Border *border)
{
    out->x = point->x + border->x;
    out->z = point->z + border->z;
}

static inline void Place(Vec3 *out, const Border *middle, const Border *border)
{
    out->x = middle->x + border->x;
    out->z = middle->z + border->z;
}

void func_1809F0(Context *context, Trail *trail)
{
    float gap = 0.005000000353902578f;
    int ghosts = trail->ghosts;
    float time = trail->time;
    Path *path = trail->resources->path;
    unsigned int last = path->count - 1;
    float step = 1.0f / last;
    float fade = 1.0f / ghosts;
    Border middle;
    Border delta;
    Vec3 position;
    int i;

    position.y = path->points[0].y;
    for (i = 0; i < ghosts; i++) {
        float size = 1.0f;
        float t = time - i * gap;
        unsigned int index = func_1DA670(t * last);
        float k = i * fade;
        unsigned int color = func_11CC58(0xFF0000FF, 0x00FFFFFF, k);
        float height = Lerp(size, size, k);

        if (t >= 1.0f) {
            Point *point = &path->points[last];

            PlaceAtPoint(&position, point, &D_00383630[last - 1]);
            func_097E20(context, &position, D_001F770C, 1.0f, height, color, 0);
            PlaceAtPoint(&position, point, &D_003836C8[last - 1]);
            func_097E20(context, &position, D_001F770C, 1.0f, height, color, 0);
        } else {
            float start = step * index;
            float end = step * (index + 1);
            float part = (t - start) / (end - start);
            Point *a = &path->points[index];
            Point *b = &path->points[index + 1];

            Sub(&delta, b, a);
            AddScaled(&middle, a, &delta, part);
            Place(&position, &middle, &D_00383630[index]);
            func_097E20(context, &position, D_001F770C, 1.0f, height, color, 0);
            Place(&position, &middle, &D_003836C8[index]);
            func_097E20(context, &position, D_001F770C, 1.0f, height, color, 0);
        }
    }
}
