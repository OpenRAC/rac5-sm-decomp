/* RAC5 role
 * Symbol: func_0A2C58
 * Name: BuildRimLitSphereBand
 * Kind: descriptive
 * Subsystem: Rendering / Procedural meshes
 * Confidence: medium
 * Behavior: Fills a vertex buffer with the triangle strip of a unit sphere
 *   band between two polar angles, row by row, with texture coordinates and
 *   white vertices. The alpha of each vertex is the row alpha divided by the
 *   fourth power of one plus the absolute cosine between its position and the
 *   direction from a point on the axis, so the surface is strongest at its
 *   silhouette. The first and last rows get zero alpha.
 * Evidence: Both row angles are advanced with cosf and sqrtf rotations,
 *   positions are written as x, y and the cosine with w equal to one, and the
 *   axis distance argument is subtracted from the third coordinate before the
 *   length and dot product. The ShieldEffect helper LEVEL_04_07DEF8 sizes and
 *   allocates the buffer and passes ring count, segment count, two angles and
 *   the distance.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0A2C58, LEVEL_06.REL + 0x098218,
 *   LEVEL_08.REL + 0x0A8340 and 2 more placements of this source; 5 complete
 *   USA placements share this behavior
 */

/* LEVEL_04.REL:0x0A2C58 */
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
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes shorter */
        SetTexture(vertex, uv);
        SetColor(vertex, color);
        SetPosition(vertex, x, y, z);
    } while (0);
}

static inline float Rim(float x, float y, float z, float dz)
{
    float rim;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
        float k = 1.0f / Sqrt(x * x + y * y + dz * dz);
        float facing = fabsf((x * x + y * y + z * dz) * k) + 1.0f;

        rim = 1.0f / (facing * facing * (facing * facing));
    } while (0);
    return rim;
}

static inline unsigned int WithHorizontal(unsigned int uv, unsigned int u)
{
    return (uv & 0xFFFF0000) | u;
}

static inline unsigned int Shade(float alpha, float rim)
{
    return ((int)(alpha * rim) << 24) | 0xFFFFFF;
}

void func_0A2C58(Vertex *vertices, int count, int rows, int columns, float first, float last, float eye)
{
    float step = (last - first) * (1.0f / ((float)rows - 1.0f));
    float part = 1.0f / (float)columns;
    float row_cosine, row_sine;
    float angle;
    float column_cosine, column_sine;
    unsigned int uv;
    int column_step, row_step;
    unsigned int next_uv;
    float first_cosine, first_sine;
    float alpha;
    Vertex *vertex;
    Vertex *end;
    Vertex *last_row;
    float next_sine, next_cosine;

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
    last_row = end - (columns + 1) * 2;
    alpha = 0.0f;
    next_sine = first_sine;
    next_cosine = first_cosine;
    do {
        float before, next_before;
        float sine, cosine;
        float next_alpha;
        float x, y;
        float next_x, next_y;
        Vertex *row_end;

        before = next_sine;
        next_before = next_cosine;
        sine = before;
        cosine = next_before;
        next_cosine = row_cosine * next_before - row_sine * before;
        next_sine = row_cosine * before + row_sine * next_before;
        x = before;
        y = 0.0f;
        next_x = next_sine;
        next_y = 0.0f;
        next_alpha = 255.0f;
        if (vertex == last_row)
            next_alpha = 0.0f;
        row_end = vertex + columns * 2;
        do {
            unsigned int color = Shade(alpha, Rim(x, y, cosine, cosine - eye));
            unsigned int next_color = Shade(next_alpha, Rim(next_x, next_y, next_cosine, next_cosine - eye));

            SetVertex(&vertex[0], uv, color, x, y, cosine);
            SetVertex(&vertex[1], next_uv, next_color, next_x, next_y, next_cosine);
            vertex += 2;
            uv += column_step;
            next_uv += column_step;
            {
                float old_x = x;
                float old_next_x = next_x;

                x = column_cosine * old_x - column_sine * y;
                y = column_cosine * y + column_sine * old_x;
                next_x = column_cosine * old_next_x - column_sine * next_y;
                next_y = column_cosine * next_y + column_sine * old_next_x;
            }
        } while (vertex != row_end);
        {
            unsigned int color = Shade(alpha, Rim(sine, 0.0f, cosine, cosine - eye));
            unsigned int next_color = Shade(next_alpha, Rim(next_sine, 0.0f, next_cosine, next_cosine - eye));

            uv = WithHorizontal(uv, 0x8000);
            next_uv = WithHorizontal(next_uv, 0x8000);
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
        alpha = 255.0f;
    } while (vertex != end);
}
