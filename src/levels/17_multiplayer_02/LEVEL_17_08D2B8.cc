/* RAC5 role
 * Symbol: func_08D2B8
 * Name: AddRotatedQuad
 * Kind: descriptive
 * Subsystem: Render / Immediate drawing
 * Confidence: high
 * Behavior: Adds a flat quad of one color to the vertex list of every active
 *   view. It takes a position, a facing direction, a half width, a half height
 *   and a turn as sine and cosine, builds the two side directions, computes
 *   the four corners and writes six vertices, the first and last ones clear so
 *   that quads can follow each other in one strip. It stops when a view has no
 *   room left.
 * Evidence: D_00197A44 is the mask of active views, D_00245450 and
 *   D_00245458 hold the write position and the free size of each view,
 *   D_001B8B28 and D_001B8B50 give vertex size and alignment by format,
 *   func_104A18 builds the two directions and func_089F30 opens a new mesh
 *   record.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x08D2B8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x08D2B8 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vertex {
    float u;
    float v;
    float q;
    float pad_0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
};

struct Basis {
    Vec3 left;
    Vec3 up;
    Vec3 front;
};

extern "C" {
extern unsigned int D_00197A44;
extern int D_001B8B28[];
extern int D_001B8B50[];
extern int D_00245450[2];
extern int D_00245458[2];
extern int D_00245470[2];
extern int D_00245478[2];
extern int D_00245480[2];

extern void func_104A18(Vec3 *left, Vec3 *up, const Vec3 *front);
extern int func_089F30(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
}

static inline Vertex *AllocateVertices(unsigned int view, int count, unsigned int key, int format, int blend, int texture)
{
    int mask = D_001B8B50[format] - 1;
    int old = D_00245450[view];
    int start = (old + mask) & ~mask;
    int size = count * D_001B8B28[format];
    int left = D_00245458[view] - (start - old);

    if (left < size)
        return 0;
    D_00245480[view] = -1;
    D_00245458[view] = left - size;
    D_00245470[view] = 0;
    D_00245478[view] = 0;
    D_00245450[view] = start + size;
    if (!func_089F30(start, count, key, blend, texture, 0, view))
        return 0;
    return (Vertex *)start;
}

static inline void SetTexture(Vertex *vertex, float u, float v)
{
    vertex->u = u;
    vertex->v = v;
    vertex->q = 1.0f;
}

static inline void SetColor(Vertex *vertex, float red, float green, float blue, float alpha)
{
    vertex->red = red;
    vertex->green = green;
    vertex->blue = blue;
    vertex->alpha = alpha;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->red = (color & 0xFF) * 0.5f;
    vertex->green = ((color & 0xFF00) >> 8) * 0.5f;
    vertex->blue = ((color & 0xFF0000) >> 16) * 0.5f;
    vertex->alpha = ((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static inline void SetVertex(Vertex *vertex, float u, float v, unsigned int color, float x, float y, float z)
{
    SetTexture(vertex, u, v);
    SetColor(vertex, color);
    SetPosition(vertex, x, y, z);
}

static inline void SetClearVertex(Vertex *vertex, float u, float v, float x, float y, float z)
{
    SetTexture(vertex, u, v);
    SetColor(vertex, 0.0f, 0.0f, 0.0f, 0.0f);
    SetPosition(vertex, x, y, z);
}

#define ADD_VERTEX(call) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 108 of 523 words differ */ \
        call; \
    } while (0)

#define SET_CLEAR_VERTEX(vertex, s, t, px, py, pz) \
    { \
        ADD_VERTEX(SetClearVertex(vertex, s, t, px, py, pz)); \
    }

#define SET_VERTEX(vertex, s, t, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 108 of 523 words differ */ \
        ADD_VERTEX(SetVertex(vertex, s, t, color, px, py, pz)); \
    } while (0)

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Multiply(Vec3 *out, float s)
{
    out->x *= s;
    out->y *= s;
    out->z *= s;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float s)
{
    Copy(out, in);
    Multiply(out, s);
}

static inline void AddScaled(Vec3 *out, float s, const Vec3 *in)
{
    out->x = s * in->x + out->x;
    out->y = s * in->y + out->y;
    out->z = s * in->z + out->z;
}

static inline void BuildBasis(Basis *basis, const Vec3 *front)
{
    func_104A18(&basis->left, &basis->up, front);
    Copy(&basis->front, front);
}

extern "C" void func_08D2B8(const Vec3 *position, const Vec3 *front, unsigned int key, unsigned int color, float width, float height, float sine, float cosine)
{
    unsigned int i;
    int format;

    key = (key & ~0x3C) | 0x18;
    key = (key & ~3) | 1;
    format = key >> 2 & 0xF;
    for (i = 0; i < 2; i++) {
        if (D_00197A44 & (1 << i)) {
            Vertex *vertex = AllocateVertices(i, 6, key, format, 0, 0);

            if (!vertex)
                return;

            Basis basis;
            Vec3 side;
            Vec3 rise;

            BuildBasis(&basis, front);
            Scale(&side, &basis.up, sine);
            Scale(&rise, &basis.left, -sine);
            AddScaled(&side, cosine, &basis.left);
            AddScaled(&rise, cosine, &basis.up);

            float side_x = side.x * width;
            float side_y = side.y * width;
            float side_z = side.z * width;
            float left_x = position->x - side_x;
            float left_y = position->y - side_y;
            float left_z = position->z - side_z;
            float rise_x = rise.x * height;
            float rise_y = rise.y * height;
            float rise_z = rise.z * height;
            float right_x = position->x + side_x;
            float right_y = position->y + side_y;
            float right_z = position->z + side_z;
            float left_low_x = left_x - rise_x;
            float left_low_y = left_y - rise_y;
            float left_low_z = left_z - rise_z;
            float left_high_x = left_x + rise_x;
            float left_high_y = left_y + rise_y;
            float left_high_z = left_z + rise_z;
            float right_low_x = right_x - rise_x;
            float right_low_y = right_y - rise_y;
            float right_low_z = right_z - rise_z;
            float right_high_x = right_x + rise_x;
            float right_high_y = right_y + rise_y;
            float right_high_z = right_z + rise_z;
            float zero = 0.0f;

            SET_CLEAR_VERTEX(&vertex[0], zero, zero, left_low_x, left_low_y, left_low_z);
            SET_VERTEX(&vertex[1], zero, zero, color, left_low_x, left_low_y, left_low_z);
            SET_VERTEX(&vertex[2], zero, 1.0f, color, left_high_x, left_high_y, left_high_z);
            SET_VERTEX(&vertex[3], 1.0f, zero, color, right_low_x, right_low_y, right_low_z);
            SET_VERTEX(&vertex[4], 1.0f, 1.0f, color, right_high_x, right_high_y, right_high_z);
            SET_CLEAR_VERTEX(&vertex[5], 1.0f, 1.0f, right_high_x, right_high_y, right_high_z);
        }
    }
}
