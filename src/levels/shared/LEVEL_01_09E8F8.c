/* RAC5 role
 * Symbol: func_09E8F8
 * Name: BuildSphereBand
 * Kind: descriptive
 * Subsystem: Graphics / Shape meshes
 * Confidence: high
 * Behavior: Fills a vertex buffer with one triangle strip that covers the
 *   band of a sphere between two angles, row by row. Sine and cosine are
 *   advanced by rotation, each vertex gets a texture coordinate in units of
 *   1/32768, a gray color that fades with the side coordinate, and a position
 *   with w set to 1. Every row ends with a closing pair and one repeated
 *   vertex that joins it to the next row; the inverted form stores 255 minus
 *   the shade in the alpha channel.
 * Evidence: The caller at 0x181910 computes the count as (2 * (columns + 1)
 *   + 1) * (rows - 1) - 1, which is exactly the number of vertices written
 *   here. The meaning of the fade argument follows from its product with the
 *   absolute side coordinate only.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09E8F8, LEVEL_02.REL + 0x0A51E8,
 *   LEVEL_03.REL + 0x09E680 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x09E8F8 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float r;
    float g;
    float b;
    float a;
} Color;

typedef struct {
    Vec4 texture;
    Color color;
    Vec4 position;
} Vertex;

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetTexture(Vertex *vertex, unsigned int uv)
{
    vertex->texture.x = (float)(uv & 0xFFFF) * 3.0517578125e-05f;
    vertex->texture.y = (float)((uv >> 16) & 0xFFFF) * 3.0517578125e-05f;
    vertex->texture.z = 1.0f;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->color.r = (float)(color & 0xFF) * 0.5f;
    vertex->color.g = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->color.b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->color.a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->position.x = x;
    vertex->position.y = y;
    vertex->position.z = z;
    vertex->position.w = 1.0f;
}

static inline void SetVertex(Vertex *vertex, unsigned int uv, unsigned int color, float x, float y, float z)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes shorter */
        SetTexture(vertex, uv);
        SetColor(vertex, color);
        SetPosition(vertex, x, y, z);
    } while (0);
}

static inline unsigned int Pack(int a, int r, int g, int b)
{
    return (a << 24) | (r << 16) | (g << 8) | b;
}

static inline float Edge(float side, float fade)
{
    return 1.0f - fabsf(side) * fade;
}

static inline int Shade(float height, float edge)
{
    return (int)(height * 255.0f * height * edge);
}

void func_09E8F8(Vertex *vertices, int count, int rows, int columns, float first, float last, float fade, int inverted)
{
    Vertex *vertex;
    Vertex *end;
    Vertex *row_end;
    float step = (last - first) * (1.0f / ((float)rows - 1.0f));
    float part = 1.0f / (float)columns;
    float row_sine, row_cosine;
    float column_sine, column_cosine;
    float angle;
    float sine, cosine;
    float next_sine, next_cosine;
    float first_sine, first_cosine;
    float x, y;
    float before, next_before;
    float next_x, next_y;
    unsigned int uv, next_uv;
    int column_step, row_step;

    row_cosine = cosf(step);
    row_sine = Sqrt(1.0f - row_cosine * row_cosine);
    if (step < 0.0f)
        row_sine = -row_sine;
    angle = part * 6.2831854820251465f;
    column_cosine = cosf(angle);
    column_sine = Sqrt(1.0f - column_cosine * column_cosine);
    if (angle < 0.0f)
        column_sine = -column_sine;
    uv = 0;
    column_step = 0x8000 / columns;
    row_step = (0x8000 / (rows - 1)) << 16;
    next_uv = row_step;
    first_cosine = cosf(first);
    first_sine = Sqrt(1.0f - first_cosine * first_cosine);
    if (first < 0.0f)
        first_sine = -first_sine;
    vertex = vertices;
    end = vertex + count;
    next_sine = first_sine;
    next_cosine = first_cosine;
    do {
        before = next_cosine;
        next_before = next_sine;
        cosine = before;
        sine = next_before;
        next_cosine = row_cosine * cosine - row_sine * sine;
        next_sine = row_cosine * sine + row_sine * cosine;
        x = sine;
        y = 0.0f;
        next_x = next_sine;
        next_y = 0.0f;
        row_end = vertex + columns * 2;
        do {
            float edge = Edge(y, fade);
            float next_edge = Edge(next_y, fade);
            int shade = Shade(cosine, edge);
            int next_shade = Shade(next_cosine, next_edge);
            unsigned int color, next_color;

            if (inverted) {
                color = Pack(255 - shade, shade, shade, shade);
                next_color = Pack(255 - next_shade, next_shade, next_shade, next_shade);
            } else {
                color = Pack(shade, shade, shade, shade);
                next_color = Pack(next_shade, next_shade, next_shade, next_shade);
            }
            SetVertex(&vertex[0], uv, color, x, y, cosine);
            SetVertex(&vertex[1], next_uv, next_color, next_x, next_y, next_cosine);
            vertex += 2;
            uv += column_step;
            next_uv += column_step;
            before = x;
            next_before = next_x;
            x = column_cosine * before - column_sine * y;
            y = column_cosine * y + column_sine * before;
            next_x = column_cosine * next_before - column_sine * next_y;
            next_y = column_cosine * next_y + column_sine * next_before;
        } while (vertex != row_end);
        {
            float edge = Edge(y, fade);
            float next_edge = Edge(next_y, fade);
            int shade = Shade(cosine, edge);
            int next_shade = Shade(next_cosine, next_edge);
            unsigned int color, next_color;

            if (inverted) {
                color = Pack(255 - shade, shade, shade, shade);
                next_color = Pack(255 - next_shade, next_shade, next_shade, next_shade);
            } else {
                color = Pack(shade, shade, shade, shade);
                next_color = Pack(next_shade, next_shade, next_shade, next_shade);
            }
            uv = (uv & 0xFFFF0000) | 0x8000;
            next_uv = (next_uv & 0xFFFF0000) | 0x8000;
            SetVertex(&vertex[0], uv, color, sine, 0.0f, cosine);
            SetVertex(&vertex[1], next_uv, next_color, next_sine, 0.0f, next_cosine);
            vertex += 2;
            if (vertex != end) {
                SetVertex(vertex, next_uv, next_color, next_sine, 0.0f, next_cosine);
                vertex++;
            }
        }
        next_uv &= 0xFFFF0000;
        uv = next_uv;
        next_uv += row_step;
    } while (vertex != end);
}
