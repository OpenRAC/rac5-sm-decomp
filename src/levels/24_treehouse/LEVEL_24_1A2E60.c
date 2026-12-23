/* RAC5 role
 * Symbol: func_1A2E60
 * Name: DrawRotatedRing
 * Kind: descriptive
 * Subsystem: Effects / Mesh rings
 * Confidence: medium
 * Behavior: Draws a ring of sprites as one strip. It reserves twice the
 *   ring's count plus one vertices from the dynamic vertex buffer, queues a
 *   mesh with a color faded by the given strength, and returns without drawing
 *   when the buffer is full. Each step writes one vertex at the current 2D
 *   point, with its texture coordinate packed from the unit square, followed
 *   by the center vertex, and then turns the point by the sine and cosine
 *   stored in the ring.
 * Evidence: D_002684C8 and D_002684D0 are the write position and the free
 *   space of the vertex buffer, D_001E16F8 and D_001E1720 give the vertex size
 *   and alignment of a format key, and func_0918C8 receives the mesh record.
 *   The effect that owns the ring is not named by this code.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A2E60; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A2E60 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    int kind;
    void *transform;
    Vec2 offset;
    Vec2 scale;
    unsigned int color;
} Mesh;

typedef struct {
    unsigned int color;
    int count;
    char pad08[4];
    Vec2 scale;
    char pad14[0xC];
    int state;
    float sine;
    float cosine;
} Ring;

typedef struct {
    Vec2 point;
    Vec2 offset;
} Spin;

extern int D_001E16F8[];
extern int D_001E1720[];
extern int D_002684C8[];
extern int D_002684D0[];
extern int D_002684E8[];
extern int D_002684F0[];
extern int D_002684F8[];

extern int func_0918C8(int vertices, int count, int state, int kind, int e, Mesh *mesh, unsigned int view);

static __inline__ unsigned int Fade(const Ring *ring, float strength)
{
    float r = strength * (ring->color & 0xFF);
    float g = strength * ((ring->color >> 8) & 0xFF);
    float b = strength * ((ring->color >> 16) & 0xFF);
    float a = strength * ((ring->color >> 24) & 0xFF);

    return ((int)a << 24) | ((int)b << 16) | ((int)g << 8) | (int)r;
}

static __inline__ Vertex *Submit(int count, int state, Mesh *mesh)
{
    int size = count * D_001E16F8[(state >> 2) & 15];
    int align = D_001E1720[(state >> 2) & 15] - 1;
    int start = (D_002684C8[0] + align) & ~align;
    int left = D_002684D0[0] - (start - D_002684C8[0]);

    if (left < size)
        return 0;
    D_002684E8[0] = 0;
    D_002684F0[0] = 0;
    D_002684F8[0] = -1;
    D_002684D0[0] = left - size;
    D_002684C8[0] = start + size;
    if (func_0918C8(start, count, state, count, 0, mesh, 0) == 0)
        return 0;
    return (Vertex *)start;
}

static __inline__ unsigned int PackUv(float u, float v)
{
    return (int)((u + 1.0f) * 16384.0f) | ((int)((v + 1.0f) * 16384.0f) << 16);
}

#define SET_VERTEX(vertex, uv, color, x_, y_)                 \
    do {                                                      \
        Vertex *v_ = (vertex);                                \
        v_->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f);          \
        v_->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f);  \
        v_->q = 1.0f;                                         \
        v_->red = (color);                                    \
        v_->green = (color);                                  \
        v_->blue = (color);                                   \
        v_->alpha = (color);                                  \
        v_->x = (x_);                                         \
        v_->y = (y_);                                         \
        v_->z = 0.0f;                                         \
        v_->w = 1.0f;                                         \
    } while (0)

static __inline__ void SetVertex(Vertex *vertex, unsigned int uv, float x, float y)
{
    SET_VERTEX(vertex, uv, 127.5f, x, y);
}

void func_1A2E60(const Spin *spin, const Ring *ring, void *transform, float strength, float radius)
{
    int count = ring->count;
    int total = count * 2 + 1;
    unsigned int color = Fade(ring, strength);
    int state = ring->state;
    float sine = ring->sine;
    float cosine = ring->cosine;
    Mesh mesh;
    Vertex center;
    Vertex *vertices;
    Vertex *vertex;
    float x;
    float y;

    mesh.kind = 0xF;
    mesh.transform = transform;
    mesh.offset = spin->offset;
    mesh.scale = ring->scale;
    mesh.color = color;
    vertices = Submit(total, state, &mesh);
    if (vertices == 0)
        return;
    vertex = vertices;
    SET_VERTEX(&center, 0x40004000, 0.0f, 0.0f, 0.0f);
    x = spin->point.x;
    y = spin->point.y;
    for (;;) {
        unsigned int uv = PackUv(x, y);
        float next_x;
        float next_y;

        SetVertex(vertex, uv, radius * x, radius * y);
        vertex++;
        *vertex = center;
        vertex++;
        if (--count == 0)
            break;
        next_x = cosine * x - sine * y;
        next_y = cosine * y + sine * x;
        x = next_x;
        y = next_y;
    }
    *vertex = center;
}
