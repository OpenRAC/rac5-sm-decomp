/* RAC5 role
 * Symbol: func_1839D0
 * Name: DrawWingedParticle
 * Kind: descriptive
 * Subsystem: Boss / Bomb
 * Confidence: high
 * Behavior: Draws one particle of the boss bomb as two wings that share an
 *   edge. The wings beat by up to 45 degrees with the sine of the particle
 *   phase and extend by the given size along the side, up and heading axes of
 *   the particle. The particle position is turned by the axes of the object
 *   and moved to the given center, or used as it is when there is no center.
 *   The strip of six vertices takes its color from the table D_0038E048 by
 *   particle index; its first and last vertices have no color.
 * Evidence: sinf, cosf and a square root give the wing angle, and
 *   func_095FD0 queues six 48-byte vertices reserved from the buffer at
 *   D_002884C8 with the texture word D_00283D04. The accepted frame update of
 *   the bomb calls it once per particle, and D_0038E048 is filled with 150
 *   random bright colors. What animal the particles show is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1839D0; one complete USA placement
 */

/* LEVEL_05.REL:0x1839D0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float u, v, q;
    int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vec4 x, y, z;
} Basis;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
    char pad30[0x10];
    float phase;
} Flyer;

typedef struct Mesh Mesh;

extern int D_001FF878[];
extern int D_001FF8A0[];
extern int D_00283D04;
extern int D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];
extern unsigned int D_0038E048[];

extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_095FD0(int vertices, int count, int state, int kind, int e, Mesh *mesh, unsigned int view);

static __inline__ Vertex *Submit(int count, unsigned int state, Mesh *mesh)
{
    int size = count * D_001FF878[(state >> 2) & 15];
    int align = D_001FF8A0[(state >> 2) & 15] - 1;
    int start = (D_002884C8[0] + align) & ~align;
    int left = D_002884D0[0] - (start - D_002884C8[0]);

    if (left < size)
        return 0;
    D_002884E8[0] = 0;
    D_002884F0[0] = 0;
    D_002884F8[0] = -1;
    D_002884D0[0] = left - size;
    D_002884C8[0] = start + size;
    if (func_095FD0(start, count, state, 0, 0, mesh, 0) == 0)
        return 0;
    return (Vertex *)start;
}

#define SET_VERTEX(vertex, u_, t_, x_, y_, z_, red_, green_, blue_, alpha_) \
    do { \
        Vertex *v_ = (vertex); \
        v_->u = (u_); \
        v_->v = (t_); \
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

#define SET_COLOR_VERTEX(vertex, u_, t_, x_, y_, z_, color_) \
    SET_VERTEX(vertex, u_, t_, x_, y_, z_, \
               ((color_) & 0xFF) * 0.5f, (((color_) & 0xFF00) >> 8) * 0.5f, \
               (((color_) & 0xFF0000) >> 16) * 0.5f, (((color_) & 0xFF000000) >> 24) * 0.5f)

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void func_1839D0(const Basis *basis, const Vec3 *origin, const Flyer *flyer, int kind, float size)
{
    int state = (D_00283D04 << 16) | 0x5000F019;
    Vertex *vertex = Submit(6, state, 0);
    const Vec4 *axis_y;
    const Vec4 *axis_z;
    const Vec3 *position;
    const Vec3 *up;
    const Vec3 *forward;
    float angle, sine, cosine;
    float right_x, right_y, right_z;
    float up_x, up_y, up_z;
    float forward_x, forward_y, forward_z;
    float x, y, z;
    float left_x, left_y, left_z;
    float side_x, side_y, side_z;
    float length_x, length_y, length_z;
    unsigned int color;
    float across, lift;
    float lift_x, lift_y, lift_z, across_x, across_y, across_z;

    if (vertex == 0)
        return;
    axis_y = &basis->y;
    axis_z = &basis->z;
    position = &flyer->position;
    up = &flyer->up;
    forward = &flyer->forward;
    angle = sinf(flyer->phase) * 0.7853982f;
    cosine = cosf(angle);
    sine = SineFromCosine(angle, cosine);
    across = cosine * size;
    lift = sine * size;
    right_x = flyer->right.x;
    right_y = flyer->right.y;
    right_z = flyer->right.z;
    up_x = up->x;
    up_y = up->y;
    up_z = up->z;
    forward_x = forward->x;
    forward_y = forward->y;
    forward_z = forward->z;
    if (origin != 0) {
        x = origin->x + basis->x.x * position->x + axis_y->x * position->y + axis_z->x * position->z;
        y = origin->y + basis->x.y * position->x + axis_y->y * position->y + axis_z->y * position->z;
        z = origin->z + basis->x.z * position->x + axis_y->z * position->y + axis_z->z * position->z;
    } else {
        x = position->x;
        y = position->y;
        z = position->z;
    }
    color = D_0038E048[kind];
    across_x = across * right_x;
    across_y = across * right_y;
    across_z = across * right_z;
    lift_x = lift * up_x;
    lift_y = lift * up_y;
    lift_z = lift * up_z;
    left_x = lift_x - across_x;
    left_y = lift_y - across_y;
    left_z = lift_z - across_z;
    length_x = size * forward_x;
    length_y = size * forward_y;
    length_z = size * forward_z;
    side_x = lift_x + across_x;
    side_y = lift_y + across_y;
    side_z = lift_z + across_z;
    SET_VERTEX(vertex, 0.75f, 1.0f, x - length_x + left_x, y - length_y + left_y, z - length_z + left_z, 0.0f, 0.0f, 0.0f, 0.0f);
    SET_COLOR_VERTEX(vertex + 1, 0.75f, 0.0f, x + length_x + left_x, y + length_y + left_y, z + length_z + left_z, color);
    SET_COLOR_VERTEX(vertex + 2, 0.0f, 1.0f, x - length_x, y - length_y, z - length_z, color);
    SET_COLOR_VERTEX(vertex + 3, 0.0f, 0.0f, x + length_x, y + length_y, z + length_z, color);
    SET_COLOR_VERTEX(vertex + 4, 0.75f, 1.0f, x - length_x + side_x, y - length_y + side_y, z - length_z + side_z, color);
    SET_VERTEX(vertex + 5, 0.75f, 0.0f, x + length_x + side_x, y + length_y + side_y, z + length_z + side_z, 0.0f, 0.0f, 0.0f, 0.0f);
}
