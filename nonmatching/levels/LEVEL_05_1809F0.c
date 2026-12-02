/* USA LEVEL_05.REL:0x1809F0. Draws the fading pair of trails.
 * GNU EE divpad links 1,060 of 1,044 bytes; first difference +0x00 is
 * the frame size. The pinned default links 1,036 bytes with the same
 * first difference. Reopen with a measured stack-local lifetime for the
 * interpolated point and the qualified divide-spacing route.
 */
typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    char pad00[4];
    Point *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
} FadeLink;

typedef struct {
    char pad00[0x46];
    unsigned char steps;
    char pad47[0xD];
    FadeLink *link;
    char pad58[0x18];
    float phase;
} FadeObject;

typedef struct {
    float x, z;
} Offset;

struct DrawContext;

extern Offset D_00383628[];
extern Offset D_003836C0[];
extern Offset D_00383630[];
extern Offset D_003836C8[];
extern int D_001F770C;
extern unsigned int func_1DA670(float input);
extern unsigned int func_11CC58(unsigned int first, unsigned int second, float fraction);
extern void func_097E20(struct DrawContext *, float *, int, float, float, unsigned int, int);

void func_1809F0(struct DrawContext *context, FadeObject *object)
{
    Path *path = object->link->path;
    int steps = object->steps;
    unsigned int last = path->count - 1u;
    float phase = object->phase;
    float interval = 1.0f / (float)last;
    float fadeStep = 1.0f / (float)steps;
    float position[3];
    int i;

    position[1] = path->points[0].y;
    for (i = 0; i < steps; ++i) {
        float sample = phase - (float)i * 0.005000000353902578f;
        float fade = (float)i * fadeStep;
        unsigned int segment = func_1DA670(sample * (float)last);
        unsigned int colour = func_11CC58(0xFF0000FFu, 0x00FFFFFFu, fade);
        float scale = 1.0f + (1.0f - 1.0f) * fade;

        if (1.0f <= sample) {
            Point *point = &path->points[last];

            position[0] = point->x + D_00383628[last].x;
            position[2] = point->z + D_00383628[last].z;
            func_097E20(context, position, D_001F770C, 1.0f, scale, colour, 0);
            position[0] = point->x + D_003836C0[last].x;
            position[2] = point->z + D_003836C0[last].z;
            func_097E20(context, position, D_001F770C, 1.0f, scale, colour, 0);
        } else {
            float start = interval * (float)segment;
            float end = interval * (float)(segment + 1u);
            Point *first = &path->points[segment];
            Point *second = &path->points[segment + 1u];
            float p = (sample - start) / (end - start);
            float x = first->x + (second->x - first->x) * p;
            float z = first->z + (second->z - first->z) * p;

            position[0] = x + D_00383630[segment].x;
            position[2] = z + D_00383630[segment].z;
            func_097E20(context, position, D_001F770C, 1.0f, scale, colour, 0);
            position[0] = x + D_003836C8[segment].x;
            position[2] = z + D_003836C8[segment].z;
            func_097E20(context, position, D_001F770C, 1.0f, scale, colour, 0);
        }
    }
}
