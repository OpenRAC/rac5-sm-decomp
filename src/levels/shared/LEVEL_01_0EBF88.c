/* RAC5 role
 * Symbol: func_0EBF88
 * Name: BuildTrailStrip
 * Kind: descriptive
 * Subsystem: Rendering / Trails
 * Confidence: high
 * Behavior: Fills a vertex buffer with the triangle strip of a trail and
 *   returns the number of vertices written, or zero when the buffer holds
 *   fewer than four. The points of the trail are stored in a list of chunks.
 *   Each point gives two vertices, offset along its side vector on either side
 *   of the center line. Width and color are blended between the two ends of
 *   the style by the age of the point, and the texture coordinate scrolls with
 *   age. One extra vertex without color at each end joins the strip to its
 *   neighbours.
 * Evidence: The vertices are 48-byte records with texture coordinates, a
 *   color of four floats and a position, and every channel of the style colors
 *   is halved from 0..255. The walk stops when the chunk list returns to its
 *   head or limits the point count to the room left in the buffer. The trail
 *   types of OpenRAC/rac-sac-decomp (RIBBON groups) have the same list of
 *   point chunks, but the function itself was not found there, so the name is
 *   descriptive.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0EBF88, LEVEL_02.REL + 0x0F2138,
 *   LEVEL_03.REL + 0x0EA820 and 14 more placements of this source; 17 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0EBF88 */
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
} Trail;

extern float fabsf(float x);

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

int func_0EBF88(Vertex *buffer, int capacity, Trail *trail)
{
    Vertex *out = buffer;
    Vertex *limit = buffer + (capacity - 1);
    Chunk *chunk = trail->head.next;
    Point *point = chunk->points + chunk->first;
    Style *style = trail->style;
    float width_end, width_start;
    float red_end, green_end, blue_end, alpha_end;
    float red_start, green_start, blue_start, alpha_start;

    if (capacity < 4)
        return 0;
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
            float x0 = point->x + point->side_x * (low * width);
            float y0 = point->y + point->side_y * (low * width);
            float z0 = point->z + point->side_z * (low * width);

            SET_VERTEX(out, 0.0f, 0.0f, x0, y0, z0, 0.0f, 0.0f, 0.0f, 0.0f);
        }
        out++;
        for (;;) {
            int count = chunk->count;
            int room = (limit - out) / 2;
            Point *end;

            if (room < count)
                count = room;
            end = point + count;
            for (; point != end; point++) {
                float age = Max(point->age, 0.0f);
                float width = Mix(&width_start, &width_end, age) * point->width;
                float narrow = low * width;
                float wide = high * width;
                float t = point->t - scroll * age;
                float red = Mix(&red_start, &red_end, age);
                float green = Mix(&green_start, &green_end, age);
                float blue = Mix(&blue_start, &blue_end, age);
                float alpha = Mix(&alpha_start, &alpha_end, age);
                unsigned int color = ((int)alpha << 24) | (((int)blue & 0xFF) << 16) | (((int)green & 0xFF) << 8) | ((int)red & 0xFF);
                float x0 = point->x + point->side_x * narrow;
                float y0 = point->y + point->side_y * narrow;
                float z0 = point->z + point->side_z * narrow;

                x1 = point->x + point->side_x * wide;
                y1 = point->y + point->side_y * wide;
                z1 = point->z + point->side_z * wide;
                SET_COLOR_VERTEX(out, s_low, t, x0, y0, z0, color);
                SET_COLOR_VERTEX(out + 1, s_high, t, x1, y1, z1, color);
                out += 2;
            }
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
