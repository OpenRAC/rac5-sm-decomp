/* USA LEVEL_16.REL at 0x12DDB8, 8436 bytes. The three six-vertex
 * submissions use the viewport buffer and preserve the untouched vertex word.
 * Pinned GCC at -O2 -G0 links 6792 bytes with 2048 differing words at
 * this placement, beginning at byte 0. Revisit the original separate vertex
 * component lifetimes and the quadword saves around the first submission.
 * The command, matrix wrapper and buffer-count declarations need review
 * against their callers before this source can be integrated.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float elements[16];
} Mat4;

typedef struct {
    Vec3 right;
    float pad0c;
    Vec3 up;
    float pad1c;
    Vec3 axis;
} QuadAxes;

typedef struct {
    unsigned char pad00[0x1c];
    int palette_index;
    unsigned char pad20[0x78];
    float angle;
} QuadOwner;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3c[0x1c];
    QuadOwner *owner;
} QuadObject;

typedef struct {
    unsigned int outer_color;
    unsigned int rotated_color;
    float extent_scale;
    unsigned char pad0c[0x3c];
} QuadPalette;

typedef struct {
    float u;
    float v;
    float q;
    unsigned char pad0c[4];
    float rgba[4];
    Vec3 position;
    float w;
} QuadVertex;

typedef struct DisplayParameters DisplayParameters;

extern QuadPalette D_001D1480[];
extern int *D_00254150[2];
extern int D_00254158[2];
extern unsigned int D_001A4444;
extern unsigned int D_001BD568;
extern unsigned int D_001BD56C;
extern unsigned int D_001BD570;
extern int D_001C56A8[16];
extern unsigned int D_00254170[2];
extern unsigned int D_00254178[2];
extern unsigned int D_00254180[2];

extern int func_0894F0(QuadVertex *vertices, int count, unsigned int format,
                       int flags, int sort_key, DisplayParameters *parameters,
                       unsigned int viewport);
extern void func_103688(float *matrix, const Vec3 *axis, float angle);
extern void func_1044F0(Vec3 *out, Mat4 *matrix, Vec3 *point);

static __inline__ void write_vertex(QuadVertex *vertex, Vec3 position,
                                    unsigned int color, float u, float v)
{
    vertex->u = u;
    vertex->v = v;
    vertex->q = 1.0f;
    vertex->rgba[0] = (float)(color & 0xffu) * 0.5f;
    vertex->rgba[1] = (float)((color >> 8) & 0xffu) * 0.5f;
    vertex->rgba[2] = (float)((color >> 16) & 0xffu) * 0.5f;
    vertex->rgba[3] = (float)(color >> 24) * 0.5f;
    vertex->position = position;
    vertex->w = 1.0f;
}

static __inline__ void write_quad(QuadVertex *vertices, const Vec3 *points,
                                  unsigned int color)
{
    write_vertex(&vertices[0], points[0], color, 0.0f, 0.0f);
    write_vertex(&vertices[1], points[0], color, 0.0f, 0.0f);
    write_vertex(&vertices[2], points[1], color, 0.0f, 1.0f);
    write_vertex(&vertices[3], points[2], color, 1.0f, 0.0f);
    write_vertex(&vertices[4], points[3], color, 1.0f, 1.0f);
    write_vertex(&vertices[5], points[3], color, 1.0f, 1.0f);
}

static __inline__ void submit_quad(unsigned int format)
{
    unsigned int viewport;
    const int *stride = &D_001C56A8[(format & 0x3cu) >> 2];

    for (viewport = 0; viewport < 2; viewport++) {
        if (D_001A4444 & (1u << viewport)) {
            QuadVertex *vertices = (QuadVertex *)D_00254150[viewport];
            int bytes = 6 * *stride;

            D_00254170[viewport] = 0;
            D_00254178[viewport] = 0;
            D_00254180[viewport] = ~0u;
            D_00254150[viewport] = (int *)((unsigned char *)vertices + bytes);
            D_00254158[viewport] -= bytes;
            func_0894F0(vertices, 6, format, 0, 0, 0, viewport);
        }
    }
}

void func_12DDB8(QuadObject *object, const QuadAxes *axes, unsigned int viewport)
{
    QuadOwner *owner = object->owner;
    const QuadPalette *palette = &D_001D1480[owner->palette_index];
    unsigned int outer_color = palette->outer_color | 0xc8000000u;
    unsigned int rotated_color = palette->rotated_color | 0xff000000u;
    QuadVertex *vertices;
    Vec3 center;
    Vec3 right;
    Vec3 up;
    Vec3 corners[4];
    Vec3 offsets[4];
    Vec3 rotated[4];
    Mat4 matrix;
    unsigned int i;

    if (D_00254158[viewport] < 0x360) {
        return;
    }
    D_001A4444 = 1u << (viewport & 31);
    center = object->position;
    vertices = (QuadVertex *)D_00254150[viewport];

    right.x = axes->right.x * palette->extent_scale;
    right.y = axes->right.y * palette->extent_scale;
    right.z = axes->right.z * palette->extent_scale;
    up.x = axes->up.x * palette->extent_scale;
    up.y = axes->up.y * palette->extent_scale;
    up.z = axes->up.z * palette->extent_scale;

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

    write_quad(vertices, corners, outer_color);
    submit_quad(D_001BD568);

    for (i = 0; i < 4; i++) {
        offsets[i].x = (corners[i].x - center.x) * 0.6f;
        offsets[i].y = (corners[i].y - center.y) * 0.6f;
        offsets[i].z = (corners[i].z - center.z) * 0.6f;
    }
    func_103688(matrix.elements, &axes->axis, owner->angle);
    func_1044F0(&rotated[0], &matrix, &offsets[0]);
    func_1044F0(&rotated[1], &matrix, &offsets[1]);
    func_1044F0(&rotated[2], &matrix, &offsets[2]);
    func_1044F0(&rotated[3], &matrix, &offsets[3]);
    for (i = 0; i < 4; i++) {
        rotated[i].x = center.x + rotated[i].x;
        rotated[i].y = center.y + rotated[i].y;
        rotated[i].z = center.z + rotated[i].z;
    }
    write_quad(vertices + 6, rotated, rotated_color);
    submit_quad(D_001BD56C);

    for (i = 0; i < 4; i++) {
        corners[i].x = center.x + offsets[i].x * 0.9f;
        corners[i].y = center.y + offsets[i].y * 0.9f;
        corners[i].z = center.z + offsets[i].z * 0.9f;
    }
    write_quad(vertices + 12, corners, ~0u);
    submit_quad(D_001BD570);
}
