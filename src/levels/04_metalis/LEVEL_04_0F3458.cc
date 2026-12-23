/* RAC5 role
 * Symbol: func_0F3458
 * Name: BuildFramedAgingTrailStrip
 * Kind: descriptive
 * Subsystem: Rendering / Trails
 * Confidence: high
 * Behavior: Fills a vertex buffer with the triangle strip of a trail whose
 *   points are kept in the space of a moving frame, and returns the number of
 *   vertices written. It first drops the points that are too old and returns
 *   zero when none is left. Every point gives two vertices on both sides of
 *   the center line, transformed by the frame, with a width and color that
 *   change with the age of the point. Every point also ages by the step of the
 *   trail, those that do not fit included. One vertex without color at each
 *   end joins the strip to its neighbors.
 * Evidence: It has the vertex, chunk and style records of the strip builder
 *   at LEVEL_01:0x0EC790, but passes both points of a pair through func_132058
 *   with the matrix at the end of the trail record instead of adding an
 *   offset. func_0F15B0 returns the first point to draw, and func_0F16A0 only
 *   ages the points when there is no room for four vertices.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0F3458; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0F3458 */
struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct {
    float m[4][4];
} Matrix4;

typedef struct {
    float s, t, q;
    float pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    float age;
    Vec3 position;
    Vec3 side;
    float width;
    float t;
} Point;

typedef struct Chunk {
    struct Chunk *previous;
    struct Chunk *next;
    Point *points;
    unsigned short first;
    unsigned short count;
} Chunk;

typedef struct {
    int pad00;
    float widthEnd;
    float widthStart;
    unsigned int colorEnd;
    unsigned int colorStart;
    float scroll;
    float sLow;
    float sHigh;
    float center;
} Style;

typedef struct {
    Chunk head;
    char pad10[4];
    const Style *style;
    float step;
    const Matrix4 *frame;
} Trail;

typedef struct {
    Chunk *chunk;
    Point *point;
} Cursor;

extern "C" {
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern int func_0F15B0(Cursor *cursor, Chunk *head, int stride, int offset);
extern void func_0F16A0(Chunk *chunk, Point *point, Chunk *head, int stride, int offset, float amount);
extern void func_132058(Vec3 *out, const Matrix4 *matrix, const Vec3 *in);
int func_0F3458(Vertex *vertices, int capacity, Trail *trail);
}

#define SET_VERTEX(VERTEX, S, T, X, Y, Z, RED, GREEN, BLUE, ALPHA)       \
    do {                                                                 \
        Vertex *vertex = &(VERTEX);                                      \
                                                                         \
        vertex->s = (S);                                                 \
        vertex->t = (T);                                                 \
        vertex->q = 1.0f;                                                \
        vertex->red = (RED);                                             \
        vertex->green = (GREEN);                                         \
        vertex->blue = (BLUE);                                           \
        vertex->alpha = (ALPHA);                                         \
        vertex->x = (X);                                                 \
        vertex->y = (Y);                                                 \
        vertex->z = (Z);                                                 \
        vertex->w = 1.0f;                                                \
    } while (0)

#define SET_COLOR_VERTEX(VERTEX, S, T, X, Y, Z, COLOR)                   \
    SET_VERTEX(VERTEX, S, T, X, Y, Z,                                    \
               ((COLOR) & 0xFF) * 0.5f, (((COLOR) & 0xFF00) >> 8) * 0.5f, \
               (((COLOR) & 0xFF0000) >> 16) * 0.5f, (((COLOR) & 0xFF000000) >> 24) * 0.5f)

inline float Max(float a, float b)
{
    float gap = fabsf(b - a);

    return (a + b + gap) * 0.5f;
}

inline float Mix(const float &start, const float &end, float amount)
{
    return (end - start) * amount + start;
}

inline float MixColor(float start, float end, float amount)
{
    return (end - start) * amount + start;
}

int func_0F3458(Vertex *vertices, int capacity, Trail *trail)
{
    Cursor cursor;

    if (!func_0F15B0(&cursor, &trail->head, sizeof(Point), 0))
        return 0;

    const Style *style = trail->style;
    Vertex *limit = vertices + (capacity - 1);
    float step = trail->step;
    Chunk *chunk = cursor.chunk;
    Point *point = cursor.point;

    if (capacity < 4) {
        func_0F16A0(chunk, point, &trail->head, sizeof(Point), 0, -step);
        return 0;
    }

    float widthEnd = style->widthEnd;
    float widthStart = style->widthStart;
    float redEnd = style->colorEnd & 0xFF;
    float redStart = style->colorStart & 0xFF;
    float greenEnd = (style->colorEnd >> 8) & 0xFF;
    float greenStart = (style->colorStart >> 8) & 0xFF;
    float blueEnd = (style->colorEnd >> 16) & 0xFF;
    float blueStart = (style->colorStart >> 16) & 0xFF;
    float alphaEnd = (style->colorEnd >> 24) & 0xFF;
    float alphaStart = (style->colorStart >> 24) & 0xFF;
    float scroll = style->scroll;
    float sLow = style->sLow;
    float sHigh = style->sHigh;
    float low = style->center - 1.0f;
    float high = style->center + 1.0f;
    const Matrix4 *frame = trail->frame;
    float age = Max(point->age, 0.0f);
    float width = low * (Mix(widthStart, widthEnd, age) * point->width);
    float x = point->position.x;
    float y = point->position.y;
    float z = point->position.z;
    float sideX = point->side.x;
    float sideY = point->side.y;
    float sideZ = point->side.z;

    Vec3 local;
    Vec3 start = {{{x + sideX * width, y + sideY * width, z + sideZ * width}}};

    local = start;

    Vec3 right;

    func_132058(&right, frame, &local);
    SET_VERTEX(vertices[0], 0.0f, 0.0f, right.x, right.y, right.z, 0.0f, 0.0f, 0.0f, 0.0f);

    Vertex *out = vertices + 1;

    for (;;) {
        int count = chunk->count;
        int room = (limit - out) / 2;

        if (room < count)
            count = room;

        Point *end = point + count;

        for (; point != end; point++) {
            float age = Max(point->age, 0.0f);
            float width = Mix(widthStart, widthEnd, age) * point->width;
            float narrow = low * width;
            float wide = high * width;
            float t = point->t - scroll * age;
            float red = MixColor(redStart, redEnd, age);
            float green = MixColor(greenStart, greenEnd, age);
            float blue = MixColor(blueStart, blueEnd, age);
            float alpha = MixColor(alphaStart, alphaEnd, age);
            unsigned int color = ((int)alpha << 24) | (((int)blue & 0xFF) << 16) | (((int)green & 0xFF) << 8) | ((int)red & 0xFF);

            float x = point->position.x;
            float y = point->position.y;
            float z = point->position.z;
            float sideX = point->side.x;
            float sideY = point->side.y;
            float sideZ = point->side.z;

            point->age = age - step;

            Vec3 leftPoint = {{{x + sideX * narrow, y + sideY * narrow, z + sideZ * narrow}}};

            local = leftPoint;

            Vec3 localRight;
            Vec3 rightPoint = {{{x + sideX * wide, y + sideY * wide, z + sideZ * wide}}};

            localRight = rightPoint;

            Vec3 left;

            func_132058(&left, frame, &local);
            func_132058(&right, frame, &localRight);
            SET_COLOR_VERTEX(out[0], sLow, t, left.x, left.y, left.z, color);
            SET_COLOR_VERTEX(out[1], sHigh, t, right.x, right.y, right.z, color);
            out += 2;
        }

        Point *last = point + (chunk->count - count);

        for (; point != last; point++)
            point->age -= step;
        chunk = chunk->next;
        if (chunk == &trail->head)
            break;
        point = chunk->points + chunk->first;
    }
    SET_VERTEX(out[0], 0.0f, 0.0f, right.x, right.y, right.z, 0.0f, 0.0f, 0.0f, 0.0f);
    out++;
    return out - vertices;
}
