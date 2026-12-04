/* USA LEVEL_01:0x12C7B8 builds three meshes and advances their lifetime.
 * gnu-ee-trial-divpad links an 8832-byte body. The 8932-byte retail body differs at +0x0.
 * Retry from the live values and vector stack slots across the two sqrtf paths.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    float u, v, q;
    unsigned int reserved;
    float red, green, blue, alpha;
    float x, y, z, w;
} MeshVertex;

typedef struct DRAW_ExtMaterial DRAW_ExtMaterial;
typedef char MeshVertexSize[(sizeof(MeshVertex) == 0x30) ? 1 : -1];

extern char *D_001F45E4;
extern unsigned int D_001F6474;
extern float D_00217DC0[];
extern float D_00218180[];
extern unsigned int D_00206EE4, D_00206EE8, D_00206EEC;
extern int D_00210978[];
extern char *D_0029C608[];
extern int D_0029C610[];
extern unsigned int D_0029C628[], D_0029C630[], D_0029C638[];

extern int func_024628(int slot, int player);
extern void func_001000(unsigned int view);
extern char *func_0011D8(void);
extern float sqrtf(float x);
extern int func_098970(void *vertices, int count, unsigned int format,
                       int flags, int mode, const DRAW_ExtMaterial *material,
                       unsigned int view);
extern void func_123DC8(void *out, float *axis, float angle);
extern void func_125E78(Vec3 *out, Mat4 *matrix, Vec3 *point);

static __inline__ void write_vertex(MeshVertex *dst, float u, float v,
                                    unsigned int color, const Vec3 *pos)
{
    dst->u = u;
    dst->v = v;
    dst->q = 1.0f;
    dst->red = (float)(color & 0xFFu) * 0.5f;
    dst->green = (float)((color >> 8) & 0xFFu) * 0.5f;
    dst->blue = (float)((color >> 16) & 0xFFu) * 0.5f;
    dst->alpha = (float)(color >> 24) * 0.5f;
    dst->x = pos->x;
    dst->y = pos->y;
    dst->w = 1.0f;
    dst->z = pos->z;
}

static __inline__ void write_mesh(MeshVertex *dst, unsigned int color,
                                  const Vec3 *corners)
{
    write_vertex(dst + 0, 0.0f, 0.0f, color, corners + 0);
    write_vertex(dst + 1, 0.0f, 0.0f, color, corners + 0);
    write_vertex(dst + 2, 0.0f, 1.0f, color, corners + 1);
    write_vertex(dst + 3, 1.0f, 0.0f, color, corners + 2);
    write_vertex(dst + 4, 1.0f, 1.0f, color, corners + 3);
    write_vertex(dst + 5, 1.0f, 1.0f, color, corners + 3);
}

static __inline__ void submit_mesh(unsigned int format)
{
    int *stride = D_00210978 + ((format & 0x3Cu) >> 2);
    unsigned int view;

    for (view = 0; view < 1; ++view) {
        if (D_001F6474 & (1u << view)) {
            char *vertices = D_0029C608[view];
            int bytes = *stride * 6;

            D_0029C628[view] = 0;
            D_0029C630[view] = 0;
            D_0029C638[view] = ~0u;
            D_0029C608[view] = vertices + bytes;
            D_0029C610[view] -= bytes;
            func_098970(vertices, 6, format, 0, 0, 0, view);
        }
    }
}

void func_12C7B8(char *object, char *block, unsigned int index)
{
    float *transform = (float *)object;
    float *state = (float *)block;
    float *view;
    MeshVertex *vertices;
    unsigned int rgb, alpha, glow_alpha, outer_alpha;
    unsigned int outer_color, glow_color, core_color;
    float x, y, z;
    float a, b;
    Vec3 center, right, up;
    Vec3 corners[4], offsets[4], rotated[4], inner[4];
    Mat4 rotation;

    if (state[0] == 0.0f)
        return;

    outer_alpha = 200;
    alpha = 255;
    glow_alpha = 255;
    if (state[0] < 1.5f) {
        outer_alpha = 50;
        alpha = 63;
        glow_alpha = 63;
    }

    if (*(int *)(func_024628(2, *(int *)(D_001F45E4 + 0xF8)) + 0x3C) == 1)
        rgb = 0xFFA060u;
    else
        rgb = 0x4080FFu;

    core_color = rgb | (alpha << 24);
    outer_color = rgb | (outer_alpha << 24);
    glow_color = 0xFFFFFFu | (glow_alpha << 24);
    if (D_0029C610[index] < 0x360)
        return;

    vertices = (MeshVertex *)D_0029C608[index];
    func_001000(index);
    D_001F6474 = 1u << index;
    if (func_0011D8())
        view = (float *)func_0011D8();
    else
        view = D_00217DC0;

    x = transform[0];
    y = transform[1];
    z = transform[2];
    a = D_00218180[0] / sqrtf(x * x + y * y + z * z);
    center.x = a * transform[0];
    center.y = a * transform[1];
    center.z = a * transform[2];

    x = transform[4];
    y = transform[5];
    z = transform[6];
    b = D_00218180[1] / sqrtf(x * x + y * y + z * z);
    center.x = center.x + b * transform[4] + transform[12];
    center.y = center.y + b * transform[5] + transform[13];
    center.z = center.z + b * transform[6] + transform[14];

    right.x = view[0] * 1.2f;
    right.y = view[1] * 1.2f;
    right.z = view[2] * 1.2f;
    up.x = view[4] * 1.2f;
    up.y = view[5] * 1.2f;
    up.z = view[6] * 1.2f;

    corners[0].x = (center.x + up.x) + right.x;
    corners[0].y = (center.y + up.y) + right.y;
    corners[0].z = (center.z + up.z) + right.z;
    corners[1].x = (center.x + up.x) - right.x;
    corners[1].y = (center.y + up.y) - right.y;
    corners[1].z = (center.z + up.z) - right.z;
    corners[2].x = (center.x - up.x) + right.x;
    corners[2].y = (center.y - up.y) + right.y;
    corners[2].z = (center.z - up.z) + right.z;
    corners[3].x = (center.x - up.x) - right.x;
    corners[3].y = (center.y - up.y) - right.y;
    corners[3].z = (center.z - up.z) - right.z;

    write_mesh(vertices, outer_color, corners);
    submit_mesh(D_00206EE4);

    offsets[0].x = (corners[0].x - center.x) * 0.6f;
    offsets[0].y = (corners[0].y - center.y) * 0.6f;
    offsets[0].z = (corners[0].z - center.z) * 0.6f;

    offsets[1].x = (corners[1].x - center.x) * 0.6f;
    offsets[1].y = (corners[1].y - center.y) * 0.6f;
    offsets[1].z = (corners[1].z - center.z) * 0.6f;

    offsets[2].x = (corners[2].x - center.x) * 0.6f;
    offsets[2].y = (corners[2].y - center.y) * 0.6f;
    offsets[2].z = (corners[2].z - center.z) * 0.6f;

    offsets[3].x = (corners[3].x - center.x) * 0.6f;
    offsets[3].y = (corners[3].y - center.y) * 0.6f;
    offsets[3].z = (corners[3].z - center.z) * 0.6f;
    func_123DC8(&rotation, view + 8, state[7]);
    func_125E78(rotated + 0, &rotation, offsets + 0);
    func_125E78(rotated + 1, &rotation, offsets + 1);
    func_125E78(rotated + 2, &rotation, offsets + 2);
    func_125E78(rotated + 3, &rotation, offsets + 3);
    rotated[0].x = center.x + rotated[0].x;
    rotated[0].y = center.y + rotated[0].y;
    rotated[0].z = center.z + rotated[0].z;

    rotated[1].x = center.x + rotated[1].x;
    rotated[1].y = center.y + rotated[1].y;
    rotated[1].z = center.z + rotated[1].z;

    rotated[2].x = center.x + rotated[2].x;
    rotated[2].y = center.y + rotated[2].y;
    rotated[2].z = center.z + rotated[2].z;

    rotated[3].x = center.x + rotated[3].x;
    rotated[3].y = center.y + rotated[3].y;
    rotated[3].z = center.z + rotated[3].z;
    write_mesh(vertices + 6, core_color, rotated);
    submit_mesh(D_00206EE8);

    inner[0].x = center.x + offsets[0].x * 0.7f;
    inner[0].y = center.y + offsets[0].y * 0.7f;
    inner[0].z = center.z + offsets[0].z * 0.7f;

    inner[1].x = center.x + offsets[1].x * 0.7f;
    inner[1].y = center.y + offsets[1].y * 0.7f;
    inner[1].z = center.z + offsets[1].z * 0.7f;

    inner[2].x = center.x + offsets[2].x * 0.7f;
    inner[2].y = center.y + offsets[2].y * 0.7f;
    inner[2].z = center.z + offsets[2].z * 0.7f;

    inner[3].x = center.x + offsets[3].x * 0.7f;
    inner[3].y = center.y + offsets[3].y * 0.7f;
    inner[3].z = center.z + offsets[3].z * 0.7f;
    write_mesh(vertices + 12, glow_color, inner);
    submit_mesh(D_00206EEC);

    state[0] -= 1.0f;
    if (state[0] <= 0.1f)
        state[0] = 0.0f;
}
