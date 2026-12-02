/* USA LEVEL_22.REL:0x08D858.
 * 1012 bytes at both LEVEL_22:0x08D858 and LEVEL_23:0x095238. The divpad
 * route emits 996 bytes, first differing at +0x04. Reopen on the loop-carried
 * trigonometric values, texture coordinates and floating-point save order.
 */
typedef struct {
    float u, v, tex_w;
    char pad0C[4];
    float red, green, blue, alpha;
    float x, y, z, w;
} DomeVertex;

extern float cosf(float angle);
extern float sqrtf(float square);

static __inline__ float sine_from_cosine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void put_vertex(DomeVertex *v, float u, float t, float x, float y, float z)
{
    v->u = u;
    v->v = t;
    v->tex_w = 1.0f;
    v->red = 128.0f;
    v->green = 128.0f;
    v->blue = 128.0f;
    v->alpha = 128.0f;
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

void func_08D858(float start, float finish, DomeVertex *out, int vertex_count, int rings, int sectors)
{
    float ring_angle = (finish - start) * (1.0f / ((float)rings - 1.0f));
    float sector_angle;
    float ring_cos = cosf(ring_angle);
    float ring_sin = sine_from_cosine(ring_angle, ring_cos);
    float sector_cos, sector_sin, x, z;
    int ring_step, sector_step;
    int ring_phase = 0;
    const float uv_scale = 1.0f / 32768.0f;
    DomeVertex *end = out + vertex_count;

    sector_angle = (1.0f / (float)sectors) * 6.2831854820251465f;
    sector_cos = cosf(sector_angle);
    sector_sin = sine_from_cosine(sector_angle, sector_cos);
    ring_step = 32768 / (rings - 1);
    sector_step = 32768 / sectors;
    z = cosf(start);
    x = sine_from_cosine(start, z);
    do {
        int next_phase = ring_phase + ring_step;
        int sector_phase = 0;
        float next_x = ring_cos * x + ring_sin * z;
        float next_z = ring_cos * z - ring_sin * x;
        float x0 = x, y0 = 0.0f;
        float x1 = next_x, y1 = 0.0f;
        float v0 = (float)ring_phase * uv_scale;
        float v1 = (float)next_phase * uv_scale;
        DomeVertex *ring_end = out + sectors * 2;
        do {
            float u = (float)sector_phase * uv_scale;
            float new_y0, new_y1;

            put_vertex(out, u, v0, x0, y0, z);
            put_vertex(out + 1, u, v1, x1, y1, next_z);
            out += 2;
            sector_phase += sector_step;
            new_y0 = sector_cos * y0 + sector_sin * x0;
            new_y1 = sector_cos * y1 + sector_sin * x1;
            x0 = sector_cos * x0 - sector_sin * y0;
            x1 = sector_cos * x1 - sector_sin * y1;
            y0 = new_y0;
            y1 = new_y1;
        } while (out != ring_end);
        put_vertex(out, 1.0f, v0, x, 0.0f, z);
        put_vertex(out + 1, 1.0f, v1, next_x, 0.0f, next_z);
        out += 2;
        if (out == end)
            break;
        put_vertex(out++, 1.0f, v1, next_x, 0.0f, next_z);
        ring_phase = next_phase;
        x = next_x;
        z = next_z;
    } while (out != end);
}
