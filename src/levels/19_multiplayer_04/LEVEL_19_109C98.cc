/* RAC5 role
 * Symbol: func_109C98
 * Name: DrawTimedGlow
 * Kind: descriptive
 * Subsystem: Multiplayer / Effects
 * Confidence: medium
 * Behavior: Draws a glow for one view while its timer is not zero. The glow
 *   is made of three quads of six vertices that face the camera at a fixed
 *   offset from the object: a large faint one, a smaller one that turns by the
 *   angle of the effect, and a white one in the middle. The color depends on
 *   the mode of the cell of the current player, and the glow is fainter during
 *   the last frames. The timer is lowered by one after drawing.
 * Evidence: Called by LEVEL_16:0x12D5B0 for the views 0 and 1. The vertices
 *   go to the per-view buffer D_002542D0 and each quad is submitted with
 *   func_0899A0, as the accepted particle code of this level does. func_103530
 *   builds the rotation about the camera axis. What the effect stands for in
 *   the game is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x109C98; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x109C98 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    float time;
    char pad_04[0x18];
    float angle;
} Glow;

typedef struct {
    char pad_00[0xF8];
    int column;
} Player;

typedef struct {
    char pad_00[0x3C];
    int mode;
    char pad_40[0x14];
} Cell;

typedef struct {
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
} Vertex;

extern "C" {
extern Player *D_001A3294;
extern unsigned int D_001A55C4;
extern int D_001B5B74;
extern int D_001B5B78;
extern int D_001B5B7C;
extern int D_001C68A8[];
extern Matrix D_001CDE80;
extern float D_001CE250[2];
extern int D_002542D0[2];
extern int D_002542D8[2];
extern int D_002542F0[2];
extern int D_002542F8[2];
extern int D_00254300[2];

extern void func_000BF0(int index);
extern Matrix *func_000DD0(void);
extern Cell *func_021D08(unsigned int row, int column);
extern int func_0899A0(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern void func_103530(Matrix *out, const Vec4 *axis, float angle);
extern void func_104C00(Vec3 *out, const Matrix *matrix, const Vec3 *in);
extern float sqrtf(float x);
void func_109C98(const Matrix *object, Glow *glow, unsigned int view);
}

#define SET_VERTEX(vertex, s, t, color, point) \
    do { \
        Vertex *target = (vertex); \
        target->u = (s); \
        target->v = (t); \
        target->q = 1.0f; \
        target->red = ((color) & 0xFF) * 0.5f; \
        target->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        target->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        target->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        target->x = (point).x; \
        target->y = (point).y; \
        target->z = (point).z; \
        target->w = 1.0f; \
    } while (0)

static inline void Scale(Vec3 *out, const Vec3 *in, float s)
{
    out->x = in->x * s;
    out->y = in->y * s;
    out->z = in->z * s;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SetLength(Vec3 *out, const Vec3 *in, float length)
{
    float squared = in->x * in->x + in->y * in->y + in->z * in->z;
    float k = length / sqrtf(squared);

    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void ResetView(unsigned int i)
{
    D_002542F0[i] = 0;
    D_002542F8[i] = 0;
    D_00254300[i] = -1;
}

static inline bool IsViewActive(unsigned int i)
{
    return D_001A55C4 & (1 << i);
}

static inline void DrawVertices(int count, int key)
{
    for (unsigned int i = 0; i < 2; i++) {
        if (IsViewActive(i)) {
            int data = D_002542D0[i];

            ResetView(i);
            int size = count * D_001C68A8[(key & 0x3C) >> 2];
            D_002542D0[i] = data + size;
            D_002542D8[i] -= size;
            func_0899A0(data, count, key, 0, 0, 0, i);
        }
    }
}

void func_109C98(const Matrix *object, Glow *glow, unsigned int view)
{
    if (glow->time == 0.0f)
        return;

    unsigned int alpha0 = 200;
    unsigned int alpha1 = 255;
    unsigned int alpha2 = 255;

    if (glow->time < 1.5f) {
        alpha0 = 50;
        alpha1 = 63;
        alpha2 = 63;
    }

    unsigned int outer;
    unsigned int middle;

    if (func_021D08(2, D_001A3294->column)->mode == 1) {
        outer = alpha0 << 24 | 0xFFA060;
        middle = alpha1 << 24 | 0xFFA060;
    } else {
        outer = alpha0 << 24 | 0x4080FF;
        middle = alpha1 << 24 | 0x4080FF;
    }

    unsigned int inner = alpha2 << 24 | 0xFFFFFF;
    if (D_002542D8[view] < 18 * (int)sizeof(Vertex))
        return;

    Vertex *vertices = (Vertex *)D_002542D0[view];
    func_000BF0(view);
    D_001A55C4 = 1 << view;

    const Matrix *camera = func_000DD0() ? func_000DD0() : &D_001CDE80;
    Vec3 side;
    Vec3 rise;
    Vec3 center;
    Vec3 right;
    Vec3 up;
    Vec3 corner0;
    Vec3 corner1;
    Vec3 corner2;
    Vec3 corner3;

    SetLength(&side, (const Vec3 *)&object->right, D_001CE250[0]);
    SetLength(&rise, (const Vec3 *)&object->up, D_001CE250[1]);
    center.x = side.x + rise.x + object->position.x;
    center.y = side.y + rise.y + object->position.y;
    center.z = side.z + rise.z + object->position.z;
    Scale(&right, (const Vec3 *)&camera->right, 1.2f);
    Scale(&up, (const Vec3 *)&camera->up, 1.2f);
    corner1.x = center.x + up.x - right.x;
    corner1.y = center.y + up.y - right.y;
    corner1.z = center.z + up.z - right.z;
    corner3.x = center.x - up.x - right.x;
    corner3.y = center.y - up.y - right.y;
    corner3.z = center.z - up.z - right.z;
    corner0.x = center.x + up.x + right.x;
    corner0.y = center.y + up.y + right.y;
    corner0.z = center.z + up.z + right.z;
    corner2.x = center.x - up.x + right.x;
    corner2.y = center.y - up.y + right.y;
    corner2.z = center.z - up.z + right.z;

    float u0 = 0.0f;
    float u1 = 1.0f;

    SET_VERTEX(&vertices[0], u0, 0.0f, outer, corner0);
    SET_VERTEX(&vertices[1], u0, 0.0f, outer, corner0);
    SET_VERTEX(&vertices[2], u0, 1.0f, outer, corner1);
    SET_VERTEX(&vertices[3], u1, 0.0f, outer, corner2);
    SET_VERTEX(&vertices[4], u1, 1.0f, outer, corner3);
    SET_VERTEX(&vertices[5], u1, 1.0f, outer, corner3);

    Vertex *out = vertices + 6;

    DrawVertices(6, D_001B5B74);

    Vec3 arm0;
    Vec3 arm1;
    Vec3 arm2;
    Vec3 arm3;
    Vec3 turned0;
    Vec3 turned1;
    Vec3 turned2;
    Vec3 turned3;
    Matrix turn;

    Subtract(&arm0, &corner0, &center);
    Subtract(&arm1, &corner1, &center);
    Subtract(&arm2, &corner2, &center);
    Subtract(&arm3, &corner3, &center);
    Scale(&arm0, &arm0, 0.6f);
    Scale(&arm1, &arm1, 0.6f);
    Scale(&arm2, &arm2, 0.6f);
    Scale(&arm3, &arm3, 0.6f);
    func_103530(&turn, &camera->front, glow->angle);
    func_104C00(&turned0, &turn, &arm0);
    func_104C00(&turned1, &turn, &arm1);
    func_104C00(&turned2, &turn, &arm2);
    func_104C00(&turned3, &turn, &arm3);
    Add(&corner0, &center, &turned0);
    Add(&corner1, &center, &turned1);
    Add(&corner2, &center, &turned2);
    Add(&corner3, &center, &turned3);
    SET_VERTEX(&out[0], u0, 0.0f, middle, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, middle, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, middle, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, middle, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, middle, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, middle, corner3);
    out += 6;
    DrawVertices(6, D_001B5B78);

    Scale(&arm0, &arm0, 0.7f);
    Add(&corner0, &center, &arm0);
    Scale(&arm1, &arm1, 0.7f);
    Add(&corner1, &center, &arm1);
    Scale(&arm2, &arm2, 0.7f);
    Add(&corner2, &center, &arm2);
    Scale(&arm3, &arm3, 0.7f);
    Add(&corner3, &center, &arm3);
    SET_VERTEX(&out[0], u0, 0.0f, inner, corner0);
    SET_VERTEX(&out[1], u0, 0.0f, inner, corner0);
    SET_VERTEX(&out[2], u0, 1.0f, inner, corner1);
    SET_VERTEX(&out[3], u1, 0.0f, inner, corner2);
    SET_VERTEX(&out[4], u1, 1.0f, inner, corner3);
    SET_VERTEX(&out[5], u1, 1.0f, inner, corner3);
    DrawVertices(6, D_001B5B7C);

    glow->time -= 1.0f;
    if (glow->time <= 0.1f)
        glow->time = 0.0f;
}
