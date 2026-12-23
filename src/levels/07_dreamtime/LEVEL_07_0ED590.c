/* RAC5 role
 * Symbol: func_0ED590
 * Name: BuildAgingTrailStrip
 * Kind: descriptive
 * Subsystem: Rendering / Trails
 * Confidence: high
 * Behavior: Fills a vertex buffer with the triangle strip of a trail and
 *   returns the number of vertices written. It first drops the points of the
 *   trail that are too old and returns zero when none is left. Every point
 *   gives two vertices on both sides of the center line, moved by the offset
 *   of the trail, with a width and colour that change with the age of the
 *   point. While it writes a point it also lowers its age by the step of the
 *   trail, and it does the same for the points that do not fit. One vertex
 *   without colour at each end joins the strip to its neighbours.
 * Evidence: It has the vertex, chunk and style records of the strip builder
 *   at LEVEL_01 0x0EBF88 and is installed as the draw callback by LEVEL_01
 *   0x0ED0E0 with a record size of 0x24. func_0ECBB0 finds the first live
 *   point and func_0ECCA0 only ages the points when the buffer holds fewer
 *   than four vertices. Which effects use this variant is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0ED590; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0ED590 */
typedef struct {
    float s, t, q;
    int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    float age;
    float x, y, z;
    float side_x, side_y, side_z;
    float width;
    float t;
} Point;

typedef struct Chunk {
    int pad00;
    struct Chunk *next;
    Point *points;
    unsigned short first;
    unsigned short count;
} Chunk;

typedef struct {
    int pad00;
    float width_end;
    float width_start;
    unsigned int color_end;
    unsigned int color_start;
    float scroll;
    float s_low;
    float s_high;
    float center;
} Style;

typedef struct {
    Chunk head;
    char pad10[4];
    Style *style;
    float step;
    float offset_x, offset_y, offset_z;
} Trail;

typedef struct {
    Chunk *chunk;
    Point *point;
} Cursor;

extern float fabsf(float x);
extern int func_0ECBB0(Cursor *cursor, Chunk *head, int stride, int offset);
extern void func_0ECCA0(Chunk *chunk, Point *point, Chunk *head, int stride, int offset, float amount);

#define SET_VERTEX(vertex, s_, t_, x_, y_, z_, red_, green_, blue_, alpha_) \
    do { \
        Vertex *v_ = (vertex); \
        v_->s = (s_); \
        v_->t = (t_); \
        v_->q = 1.0f; \
        v_->red = (red_); \
        v_->green = (green_); \
        v_->blue = (blue_); \
        v_->alpha = (alpha_); \
        v_->x = (x_); \
        v_->y = (y_); \
        v_->z = (z_); \
        v_->w = 1.0f; \
    } while (0)

#define SET_COLOR_VERTEX(vertex, s_, t_, x_, y_, z_, color_) \
    SET_VERTEX(vertex, s_, t_, x_, y_, z_, \
               ((color_) & 0xFF) * 0.5f, (((color_) & 0xFF00) >> 8) * 0.5f, \
               (((color_) & 0xFF0000) >> 16) * 0.5f, (((color_) & 0xFF000000) >> 24) * 0.5f)

static inline float Max(float a, float b)
{
    float gap = fabsf(b - a);

    return (a + b + gap) * 0.5f;
}

static inline float Mix(const float *start, const float *end, float age)
{
    return (*end - *start) * age + *start;
}

#define UNPACK_CHANNEL(value, color, shift) *(value) = ((color) >> (shift)) & 0xFF

int func_0ED590(Vertex *buffer, int capacity, Trail *trail)
{
    Cursor cursor;
    Vertex *out;
    Vertex *limit;
    Chunk *chunk;
    Point *point;
    Style *style;
    float step;
    float width_end, width_start;
    float red_end, green_end, blue_end, alpha_end;
    float red_start, green_start, blue_start, alpha_start;

    if (!func_0ECBB0(&cursor, &trail->head, sizeof(Point), 0))
        return 0;
    out = buffer;
    limit = buffer + (capacity - 1);
    style = trail->style;
    step = trail->step;
    chunk = cursor.chunk;
    point = cursor.point;
    if (capacity < 4) {
        func_0ECCA0(chunk, point, &trail->head, sizeof(Point), 0, -step);
        return 0;
    }
    width_end = style->width_end;
    width_start = style->width_start;
    UNPACK_CHANNEL(&red_end, style->color_end, 0);
    UNPACK_CHANNEL(&red_start, style->color_start, 0);
    UNPACK_CHANNEL(&green_end, style->color_end, 8);
    UNPACK_CHANNEL(&green_start, style->color_start, 8);
    UNPACK_CHANNEL(&blue_end, style->color_end, 16);
    UNPACK_CHANNEL(&blue_start, style->color_start, 16);
    UNPACK_CHANNEL(&alpha_end, style->color_end, 24);
    UNPACK_CHANNEL(&alpha_start, style->color_start, 24);
    {
        float scroll = style->scroll;
        float s_low = style->s_low;
        float s_high = style->s_high;
        float low = style->center - 1.0f;
        float high = style->center + 1.0f;
        float x1, y1, z1;

        {
            float age = Max(point->age, 0.0f);
            float width = Mix(&width_start, &width_end, age) * point->width;
            float px = point->x + trail->offset_x;
            float py = point->y + trail->offset_y;
            float pz = point->z + trail->offset_z;
            float x0 = px + point->side_x * (low * width);
            float y0 = py + point->side_y * (low * width);
            float z0 = pz + point->side_z * (low * width);

            SET_VERTEX(out, 0.0f, 0.0f, x0, y0, z0, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        out++;
        for (;;) {
            int count = chunk->count;
            int room = (limit - out) / 2;
            Point *end;
            Point *rest;

            if (room < count)
                count = room;
            end = point + count;
            for (; point != end; point++) {
                float age, width, narrow, wide, t;
                float red, green, blue, alpha;
                float x0, y0, z0;
                unsigned int color;

                age = Max(point->age, 0.0f);
                point->age = age - step;
                width = Mix(&width_start, &width_end, age) * point->width;
                narrow = low * width;
                wide = high * width;
                t = point->t - scroll * age;
                red = Mix(&red_start, &red_end, age);
                green = Mix(&green_start, &green_end, age);
                blue = Mix(&blue_start, &blue_end, age);
                alpha = Mix(&alpha_start, &alpha_end, age);
                color = ((int)alpha << 24) | (((int)blue & 0xFF) << 16) | (((int)green & 0xFF) << 8) | ((int)red & 0xFF);
                x0 = point->x + trail->offset_x + point->side_x * narrow;
                y0 = point->y + trail->offset_y + point->side_y * narrow;
                z0 = point->z + trail->offset_z + point->side_z * narrow;
                x1 = point->x + trail->offset_x + point->side_x * wide;
                y1 = point->y + trail->offset_y + point->side_y * wide;
                z1 = point->z + trail->offset_z + point->side_z * wide;
                SET_COLOR_VERTEX(out, s_low, t, x0, y0, z0, color);
                SET_COLOR_VERTEX(out + 1, s_high, t, x1, y1, z1, color);
                out += 2;
            }
            rest = point + (chunk->count - count);
            for (; point != rest; point++)
                point->age -= step;
            chunk = chunk->next;
            if (chunk == &trail->head)
                break;
            point = chunk->points + chunk->first;
        }
        SET_VERTEX(out, 0.0f, 0.0f, x1, y1, z1, 0.0f, 0.0f, 0.0f, 0.0f);
        out++;
    }
    return out - buffer;
}
