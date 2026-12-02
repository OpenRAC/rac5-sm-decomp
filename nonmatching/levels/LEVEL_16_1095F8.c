/* USA multiplayer render effect, LEVEL_16.REL:0x1095F8 (8,936 bytes).
 * Pinned GCC with -O2 -G0 produces 8,300 bytes at each of the four
 * reviewed placements. The first difference is the stack frame at +0x00.
 * The two sqrtf calls are present at different offsets.
 * Resume by tracing the first pass's live temporaries across the queue
 * submission and reconciling the packet cursor and byte-count types.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float remaining;
    char unknown_04[0x18];
    float angle;
} EffectState;

typedef struct {
    char unknown_00[0xF8];
    int column;
} Player;

typedef struct {
    char unknown_00[0x3C];
    int color_mode;
    char unknown_40[0x14];
} Cell;

typedef struct {
    float s;
    float t;
    float q;
    float unknown_0C;
    float rgba[4];
    Vec3 position;
    float w;
} Vertex;

extern Player *D_001A2114;
extern unsigned int D_001A4444;
extern Mat4 D_001CCC80;
extern float D_001CD050[2];
extern unsigned int D_001B49F4;
extern unsigned int D_001B49F8;
extern unsigned int D_001B49FC;
extern int D_001C56A8[16];
extern char *D_00254150[2];
extern int D_00254158[2];
extern unsigned int D_00254170[2];
extern unsigned int D_00254178[2];
extern unsigned int D_00254180[2];

extern Cell *func_0220C8(unsigned int row, int column);
extern void func_000BF0(unsigned int view);
extern char *func_000DD0(void);
extern int func_0894F0(Vertex *vertices, unsigned int count, unsigned int header,
                       unsigned int type, int offset, const void *extra,
                       unsigned int view);
extern void func_103688(Mat4 *matrix, float *axis, float angle);
extern void func_1044F0(Vec3 *dst, Mat4 *matrix, Vec3 *point);
extern float sqrtf(float value);

static __inline__ void WriteVertex(Vertex *vertex, float s, float t,
                                   unsigned int color, const Vec3 *point)
{
    vertex->s = s;
    vertex->t = t;
    vertex->q = 1.0f;
    vertex->rgba[0] = (float)(color & 255u) * 0.5f;
    vertex->rgba[1] = (float)((color >> 8) & 255u) * 0.5f;
    vertex->rgba[2] = (float)((color >> 16) & 255u) * 0.5f;
    vertex->rgba[3] = (float)(color >> 24) * 0.5f;
    vertex->position = *point;
    vertex->w = 1.0f;
}

static __inline__ void WriteQuad(Vertex *vertices, unsigned int color, const Vec3 *corner)
{
    WriteVertex(vertices + 0, 0.0f, 0.0f, color, corner + 0);
    WriteVertex(vertices + 1, 0.0f, 0.0f, color, corner + 0);
    WriteVertex(vertices + 2, 0.0f, 1.0f, color, corner + 1);
    WriteVertex(vertices + 3, 1.0f, 0.0f, color, corner + 2);
    WriteVertex(vertices + 4, 1.0f, 1.0f, color, corner + 3);
    WriteVertex(vertices + 5, 1.0f, 1.0f, color, corner + 3);
}

static __inline__ void SubmitQuad(unsigned int header)
{
    const int *stride = &D_001C56A8[(header & 0x3Cu) >> 2];
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (D_001A4444 & (1u << i)) {
            char *start = D_00254150[i];
            int remaining = D_00254158[i];
            int bytes = 6 * *stride;

            D_00254170[i] = 0;
            D_00254178[i] = 0;
            D_00254180[i] = ~0u;
            D_00254150[i] = start + bytes;
            D_00254158[i] = remaining - bytes;
            func_0894F0((Vertex *)start, 6, header, 0, 0, 0, i);
        }
    }
}

void func_1095F8(Mat4 *object, EffectState *state, unsigned int view)
{
    unsigned int rgb, outer_alpha, inner_alpha;
    const float *camera;
    Vertex *vertices;
    Vec3 center, corner[4];
    Vec3 displacement0, displacement1, displacement2, displacement3;
    Vec3 rotated0, rotated1, rotated2, rotated3;
    Mat4 rotation;
    float size, x, y, z, dx, dy, dz, scale;

    if (state->remaining == 0.0f)
        return;

    outer_alpha = 200u;
    inner_alpha = 255u;
    if (state->remaining < 1.5f) {
        outer_alpha = 50u;
        inner_alpha = 63u;
    }
    if (func_0220C8(2, D_001A2114->column)->color_mode == 1)
        rgb = 0xFFA060u;
    else
        rgb = 0x4080FFu;

    if (D_00254158[view] < 864)
        return;

    vertices = (Vertex *)D_00254150[view];
    func_000BF0(view);
    D_001A4444 = 1u << (view & 31);
    if (func_000DD0() == 0)
        camera = D_001CCC80.m;
    else
        camera = (const float *)func_000DD0();

    x = object->m[0];
    y = object->m[1];
    z = object->m[2];
    scale = D_001CD050[0] / sqrtf(x * x + y * y + z * z);
    center.x = scale * object->m[0];
    center.y = scale * object->m[1];
    center.z = scale * object->m[2];

    x = object->m[4];
    y = object->m[5];
    z = object->m[6];
    scale = D_001CD050[1] / sqrtf(x * x + y * y + z * z);
    center.x = center.x + scale * object->m[4] + object->m[12];
    center.y = center.y + scale * object->m[5] + object->m[13];
    center.z = center.z + scale * object->m[6] + object->m[14];

    size = 1.2f;
    x = camera[0] * size;
    y = camera[1] * size;
    z = camera[2] * size;
    dx = camera[4] * size;
    dy = camera[5] * size;
    dz = camera[6] * size;
    corner[0].x = (center.x + dx) + x;
    corner[0].y = (center.y + dy) + y;
    corner[0].z = (center.z + dz) + z;
    corner[1].x = (center.x + dx) - x;
    corner[1].y = (center.y + dy) - y;
    corner[1].z = (center.z + dz) - z;
    corner[2].x = (center.x - dx) + x;
    corner[2].y = (center.y - dy) + y;
    corner[2].z = (center.z - dz) + z;
    corner[3].x = (center.x - dx) - x;
    corner[3].y = (center.y - dy) - y;
    corner[3].z = (center.z - dz) - z;

    WriteQuad(vertices, rgb | (outer_alpha << 24), corner);
    SubmitQuad(D_001B49F4);
    vertices += 6;

    displacement0.x = (corner[0].x - center.x) * 0.6f;
    displacement0.y = (corner[0].y - center.y) * 0.6f;
    displacement0.z = (corner[0].z - center.z) * 0.6f;
    displacement1.x = (corner[1].x - center.x) * 0.6f;
    displacement1.y = (corner[1].y - center.y) * 0.6f;
    displacement1.z = (corner[1].z - center.z) * 0.6f;
    displacement2.x = (corner[2].x - center.x) * 0.6f;
    displacement2.y = (corner[2].y - center.y) * 0.6f;
    displacement2.z = (corner[2].z - center.z) * 0.6f;
    displacement3.x = (corner[3].x - center.x) * 0.6f;
    displacement3.y = (corner[3].y - center.y) * 0.6f;
    displacement3.z = (corner[3].z - center.z) * 0.6f;
    func_103688(&rotation, (float *)camera + 8, state->angle);
    func_1044F0(&rotated0, &rotation, &displacement0);
    func_1044F0(&rotated1, &rotation, &displacement1);
    func_1044F0(&rotated2, &rotation, &displacement2);
    func_1044F0(&rotated3, &rotation, &displacement3);
    corner[0].x = center.x + rotated0.x;
    corner[0].y = center.y + rotated0.y;
    corner[0].z = center.z + rotated0.z;
    corner[1].x = center.x + rotated1.x;
    corner[1].y = center.y + rotated1.y;
    corner[1].z = center.z + rotated1.z;
    corner[2].x = center.x + rotated2.x;
    corner[2].y = center.y + rotated2.y;
    corner[2].z = center.z + rotated2.z;
    corner[3].x = center.x + rotated3.x;
    corner[3].y = center.y + rotated3.y;
    corner[3].z = center.z + rotated3.z;

    WriteQuad(vertices, rgb | (inner_alpha << 24), corner);
    SubmitQuad(D_001B49F8);
    vertices += 6;

    corner[0].x = center.x + displacement0.x * 0.7f;
    corner[0].y = center.y + displacement0.y * 0.7f;
    corner[0].z = center.z + displacement0.z * 0.7f;
    corner[1].x = center.x + displacement1.x * 0.7f;
    corner[1].y = center.y + displacement1.y * 0.7f;
    corner[1].z = center.z + displacement1.z * 0.7f;
    corner[2].x = center.x + displacement2.x * 0.7f;
    corner[2].y = center.y + displacement2.y * 0.7f;
    corner[2].z = center.z + displacement2.z * 0.7f;
    corner[3].x = center.x + displacement3.x * 0.7f;
    corner[3].y = center.y + displacement3.y * 0.7f;
    corner[3].z = center.z + displacement3.z * 0.7f;
    WriteQuad(vertices, 0xFFFFFFu | (inner_alpha << 24), corner);
    SubmitQuad(D_001B49FC);

    state->remaining -= 1.0f;
    if (state->remaining <= 0.1f)
        state->remaining = 0.0f;
}
