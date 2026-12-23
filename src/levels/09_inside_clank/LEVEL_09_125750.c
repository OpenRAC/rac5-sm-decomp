/* RAC5 role
 * Symbol: func_125750
 * Name: DrawLayeredGlow
 * Kind: descriptive
 * Subsystem: Effects / Camera-facing glow
 * Confidence: high
 * Behavior: Draws a camera-facing glow at a fixed offset from an object for
 *   one view. It builds four corners from the camera right and up axes, writes
 *   an outer quad, a core quad turned around the camera front axis and a
 *   smaller inner quad, and submits each with its own render state. The outer
 *   and core colors depend on the team of the player and the opacity drops
 *   when little lifetime is left. Each call lowers the lifetime by one and
 *   clears it at the end.
 * Evidence: The two factors of D_00201D80 scale the normalized right and up
 *   axes of the object before its position is added. func_11D208 builds the
 *   turn from the front axis of the matrix returned by func_0011D8 and
 *   flare->angle, and func_11EF40 applies it to the corner offsets. Six
 *   vertices per quad go through func_095220 with the states D_001F09E4,
 *   D_001F09E8 and D_001F09EC.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x125750; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x125750 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    float life;
    char pad04[0x18];
    float angle;
} Flare;

typedef struct {
    char pad00[0xF8];
    int player;
} Session;

typedef struct {
    char pad00[0x3C];
    int team;
} PlayerInfo;

extern Session *D_001DE3E4;
extern unsigned int D_001E0274;
extern unsigned int D_001F09E4;
extern unsigned int D_001F09E8;
extern unsigned int D_001F09EC;
extern int D_001FA578[];
extern Matrix D_002019C0;
extern float D_00201D80[];
extern char *D_00283D88[];
extern int D_00283D90[];
extern int D_00283DA8[];
extern int D_00283DB0[];
extern int D_00283DB8[];

extern float sqrtf(float x);

extern void func_001000(unsigned int index);
extern Matrix *func_0011D8(void);
extern int func_023920(int category, int selector);
extern int func_095220(void *vertices, int count, unsigned int format, int d, int e, void *mesh, unsigned int view);
extern void func_11D208(Matrix *out, const Vec4 *axis, float angle);
extern void func_11EF40(Vec4 *out, const Matrix *matrix, const Vec4 *v);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetLength(Vec4 *out, const Vec4 *v, float length)
{
    float k = length / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

#define SET_VERTEX(vertex, u_, v_, color, position)                            \
    do {                                                                       \
        Vertex *out = &(vertex);                                               \
                                                                               \
        out->u = (u_);                                                         \
        out->v = (v_);                                                         \
        out->q = 1.0f;                                                         \
        out->red = (float)((color) & 0xFF) * 0.5f;                             \
        out->green = (float)(((color) & 0xFF00) >> 8) * 0.5f;                  \
        out->blue = (float)(((color) & 0xFF0000) >> 16) * 0.5f;                \
        out->alpha = (float)(((color) & 0xFF000000) >> 24) * 0.5f;             \
        out->x = (position)->x;                                                \
        out->y = (position)->y;                                                \
        out->z = (position)->z;                                                \
        out->w = 1.0f;                                                         \
    } while (0)

static __inline__ void SetQuad(Vertex *vertices, float left, float right, unsigned int color, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d)
{
    SET_VERTEX(vertices[0], left, 0.0f, color, a);
    SET_VERTEX(vertices[1], left, 0.0f, color, a);
    SET_VERTEX(vertices[2], left, 1.0f, color, b);
    SET_VERTEX(vertices[3], right, 0.0f, color, c);
    SET_VERTEX(vertices[4], right, 1.0f, color, d);
    SET_VERTEX(vertices[5], right, 1.0f, color, d);
}

static __inline__ void Submit(int count, unsigned int format)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E0274 & (1 << view)) {
            char *vertices = D_00283D88[view];
            int bytes;

            D_00283DA8[view] = 0;
            D_00283DB0[view] = 0;
            D_00283DB8[view] = -1;
            bytes = count * D_001FA578[(format & 0x3C) >> 2];
            D_00283D88[view] = vertices + bytes;
            D_00283D90[view] -= bytes;
            func_095220(vertices, count, format, 0, 0, 0, view);
        }
    }
}

void func_125750(Matrix *object, Flare *flare, unsigned int index)
{
    Vec4 along;
    Vec4 above;
    Vec4 center;
    Vec4 right;
    Vec4 up;
    Vec4 corner[4];
    Vec4 offset[4];
    Vec4 turned[4];
    Matrix rotation;
    Vertex *vertices;
    Vertex *quad;
    unsigned int outer_alpha;
    unsigned int core_alpha;
    unsigned int glow_alpha;
    unsigned int outer_color;
    unsigned int core_color;
    unsigned int glow_color;
    float left_u;
    float right_u;

    if (flare->life == 0.0f)
        return;
    outer_alpha = 200;
    core_alpha = 255;
    glow_alpha = 255;
    if (flare->life < 1.5f) {
        outer_alpha = 50;
        core_alpha = 63;
        glow_alpha = 63;
    }
    if (((PlayerInfo *)func_023920(2, D_001DE3E4->player))->team == 1) {
        outer_color = (outer_alpha << 24) | 0xFFA060;
        core_color = (core_alpha << 24) | 0xFFA060;
    } else {
        outer_color = (outer_alpha << 24) | 0x4080FF;
        core_color = (core_alpha << 24) | 0x4080FF;
    }
    glow_color = (glow_alpha << 24) | 0xFFFFFF;
    if (D_00283D90[index] < 0x360)
        return;
    vertices = (Vertex *)D_00283D88[index];
    func_001000(index);
    D_001E0274 = 1 << index;
    {
        Matrix *view = func_0011D8() ? func_0011D8() : &D_002019C0;

        SetLength(&along, &object->right, D_00201D80[0]);
        SetLength(&above, &object->up, D_00201D80[1]);
        center.x = along.x + above.x + object->position.x;
        center.y = along.y + above.y + object->position.y;
        center.z = along.z + above.z + object->position.z;
        Scale(&right, &view->right, 1.2f);
        Scale(&up, &view->up, 1.2f);
        corner[1].x = center.x + up.x - right.x;
        corner[1].y = center.y + up.y - right.y;
        corner[1].z = center.z + up.z - right.z;
        corner[3].x = center.x - up.x - right.x;
        corner[3].y = center.y - up.y - right.y;
        corner[3].z = center.z - up.z - right.z;
        corner[0].x = center.x + up.x + right.x;
        corner[0].y = center.y + up.y + right.y;
        corner[0].z = center.z + up.z + right.z;
        corner[2].x = center.x - up.x + right.x;
        corner[2].y = center.y - up.y + right.y;
        corner[2].z = center.z - up.z + right.z;
        left_u = 0.0f;
        right_u = 1.0f;
        SetQuad(vertices, left_u, right_u, outer_color, &corner[0], &corner[1], &corner[2], &corner[3]);
        quad = vertices + 6;
        Submit(6, D_001F09E4);
        Sub(&offset[0], &corner[0], &center);
        Sub(&offset[1], &corner[1], &center);
        Sub(&offset[2], &corner[2], &center);
        Sub(&offset[3], &corner[3], &center);
        Scale(&offset[0], &offset[0], 0.6f);
        Scale(&offset[1], &offset[1], 0.6f);
        Scale(&offset[2], &offset[2], 0.6f);
        Scale(&offset[3], &offset[3], 0.6f);
        func_11D208(&rotation, &view->front, flare->angle);
        func_11EF40(&turned[0], &rotation, &offset[0]);
        func_11EF40(&turned[1], &rotation, &offset[1]);
        func_11EF40(&turned[2], &rotation, &offset[2]);
        func_11EF40(&turned[3], &rotation, &offset[3]);
        Add(&corner[0], &center, &turned[0]);
        Add(&corner[1], &center, &turned[1]);
        Add(&corner[2], &center, &turned[2]);
        Add(&corner[3], &center, &turned[3]);
        SetQuad(quad, left_u, right_u, core_color, &corner[0], &corner[1], &corner[2], &corner[3]);
        quad += 6;
        Submit(6, D_001F09E8);
        Scale(&offset[0], &offset[0], 0.7f);
        Add(&corner[0], &center, &offset[0]);
        Scale(&offset[1], &offset[1], 0.7f);
        Add(&corner[1], &center, &offset[1]);
        Scale(&offset[2], &offset[2], 0.7f);
        Add(&corner[2], &center, &offset[2]);
        Scale(&offset[3], &offset[3], 0.7f);
        Add(&corner[3], &center, &offset[3]);
        SetQuad(quad, left_u, right_u, glow_color, &corner[0], &corner[1], &corner[2], &corner[3]);
        Submit(6, D_001F09EC);
    }
    flare->life -= 1.0f;
    if (flare->life <= 0.1f)
        flare->life = 0.0f;
}
