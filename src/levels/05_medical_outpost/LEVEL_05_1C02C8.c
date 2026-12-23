/* RAC5 role
 * Symbol: func_1C02C8
 * Name: DrawWavingRibbon
 * Kind: descriptive
 * Subsystem: Graphics / Effects
 * Confidence: high
 * Behavior: Draws a flat textured ribbon that waves like a flag. The ribbon
 *   is centred on the given position, has a width along the cross product of
 *   its two axes and a height along the up axis, and is cut into the requested
 *   number of segments. For each column a sine of the phase plus the distance
 *   times the frequency, scaled by the amplitude, moves both edge vertices
 *   along the forward axis. The texture runs once over the full width, and all
 *   vertices have the same color. The vertices are written straight into the
 *   vertex buffer of the frame, which is reserved first with the texture state
 *   of the ribbon set to strip mode.
 * Evidence: The only caller, the accepted LEVEL_05_1801B0, advances a phase
 *   by a speed, wraps it at two pi and fills this record with 10 segments, a
 *   texture handle in the high half of the state word, the position and two
 *   axes of an object, two values of its settings and a color. The reservation
 *   code and the vertex layout of 0x30 bytes are the ones of the other vertex
 *   writers (LEVEL_01_1068F0, LEVEL_01_105050). D_002165D0 holds 0x8000, the
 *   fixed-point value of one texture width.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C02C8; one complete USA placement
 */

/* LEVEL_05.REL:0x1C02C8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float u;
    float v;
    float w;
    float unused_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float q;
} Vertex;

typedef struct {
    float width;
    float height;
    int segments;
    unsigned int state;
    Vec3 position;
    float phase;
    float amplitude;
    float frequency;
    Vec3 forward;
    Vec3 up;
    unsigned int color;
} Ribbon;

extern int D_001FF878[];
extern int D_001FF8A0[];
extern const int D_002165D0[];
extern int D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];

extern float sinf(float x);
extern int func_095FD0(int vertices, int count, int state, int vertex_count, int e, int f, unsigned int view);

static __inline__ Vertex *Reserve(int count, int state, int vertex_count, unsigned int view)
{
    int cursor = D_002884C8[view];
    int mask = D_001FF8A0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_002884D0[view] - (start - cursor);
    int size = count * D_001FF878[(state >> 2) & 0xF];
    int end;
    int rest;

    if (left < size)
        return 0;
    end = start + size;
    rest = left - size;
    D_002884E8[view] = 0;
    D_002884F0[view] = 0;
    D_002884F8[view] = -1;
    D_002884D0[view] = rest;
    D_002884C8[view] = end;
    if (!func_095FD0(start, count, state, vertex_count, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ unsigned int StripState(unsigned int state)
{
    state = (state & ~3) | 1;
    state = (state & ~0x3C) | 0x18;
    return state;
}

static __inline__ unsigned int PackCoordinates(int u, int v)
{
    return u + (v << 16);
}

static __inline__ float Channel(unsigned int color, unsigned int mask, int shift)
{
    return ((color & mask) >> shift) * 0.5f;
}

#define SET_VERTEX(corner, texture, color) \
    corner->u = (texture & 0xFFFF) * 3.0517578125e-05f; \
    corner->v = ((texture >> 16) & 0xFFFF) * 3.0517578125e-05f; \
    corner->w = 1.0f; \
    corner->r = Channel(color, 0xFF, 0); \
    corner->g = Channel(color, 0xFF00, 8); \
    corner->b = Channel(color, 0xFF0000, 16); \
    corner->a = Channel(color, 0xFF000000, 24); \
    corner->q = 1.0f

void func_1C02C8(Ribbon *ribbon)
{
    unsigned int count = ribbon->segments * 2 + 2;
    Vertex *vertices = Reserve(count, StripState(ribbon->state), count, 0);
    const int *width_u = D_002165D0;
    int stride = 2;
    float forward_x = ribbon->forward.x;
    float forward_y = ribbon->forward.y;
    float forward_z = ribbon->forward.z;
    float up_y = ribbon->up.y;
    float up_z = ribbon->up.z;
    float up_x = ribbon->up.x;
    unsigned int color = ribbon->color;
    float side_x = up_y * forward_z - up_z * forward_y;
    float side_y = up_z * forward_x - up_x * forward_z;
    float side_z = up_x * forward_y - up_y * forward_x;
    float half_width = ribbon->width * 0.5f;
    float half_height = ribbon->height * 0.5f;
    float x = ribbon->position.x + -side_x * half_width;
    float y = ribbon->position.y + -side_y * half_width;
    float z = ribbon->position.z + -side_z * half_width;
    float top_x = up_x * half_height;
    float top_y = up_y * half_height;
    float top_z = up_z * half_height;
    float inverse = 1.0f / count;
    float step = inverse * ribbon->width * stride;
    unsigned int i;

    side_x *= step;
    side_y *= step;
    side_z *= step;
    for (i = 0; i < count; i += stride) {
        int start_v = 0;
        float t = i * inverse;
        float wave = sinf(t * ribbon->frequency + ribbon->phase) * ribbon->amplitude;
        unsigned int uv = PackCoordinates(*width_u * t, start_v);
        unsigned int texture;
        float offset_x, offset_y, offset_z;

        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 149 of 452 words differ */
            Vertex *corner;

            texture = uv;
            corner = &vertices[i];

            SET_VERTEX(corner, texture, color);
            corner->x = x + top_x;
            offset_x = forward_x * wave;
            corner->x += offset_x;
            corner->y = y + top_y;
            offset_y = forward_y * wave;
            corner->y += offset_y;
            corner->z = z + top_z;
            offset_z = forward_z * wave;
            corner->z += offset_z;
        } while (0);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 31 of 452 words differ */
            Vertex *corner;

            texture = uv | 0x80000000;
            corner = &vertices[i + 1];

            SET_VERTEX(corner, texture, color);
            corner->x = x - top_x + offset_x;
            corner->y = y - top_y + offset_y;
            corner->z = z - top_z + offset_z;
        } while (0);
        x += side_x;
        y += side_y;
        z += side_z;
    }
}
