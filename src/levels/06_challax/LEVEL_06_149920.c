/* RAC5 role
 * Symbol: func_149920
 * Name: DrawNearSpriteChains
 * Kind: descriptive
 * Subsystem: Rendering / Sprite chains
 * Confidence: high
 * Behavior: Draws the instances of a list as chains of screen sprites.
 *   Instances farther than 30 units are skipped and those beyond 20 units
 *   shrink. For each instance it places a number of sprites along the forward
 *   axis with a growing size, projects them, rejects the ones outside the view
 *   and writes two vertices for each into the shared vertex buffer. It then
 *   submits the vertices for every active view and moves the buffer on.
 * Evidence: func_092038 returns the camera and func_092060 the texture size,
 *   func_091680 submits the vertices; D_0020C190 holds count, color, size,
 *   offset and their steps for each kind, D_00289388 and D_00289390 are the
 *   write position and the space left.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x149920; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x149920 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Definition {
    char pad00[0x14];
    unsigned int count;
    unsigned int color;
    float size;
    float size_step;
    float offset;
    float offset_step;
} Definition;

typedef struct Instance {
    unsigned short id;
    unsigned short kind;
    Vec3 right;
    Vec3 up;
    Vec3 axis;
    Vec3 pos;
    float distance;
    char pad38[0x4C];
} Instance;

typedef struct Block {
    struct Block *next;
    char pad04[8];
    Instance *instances;
    int count;
} Block;

typedef struct List {
    char pad00[8];
    Block *first;
} List;

typedef struct Camera {
    float m[4][4];
    char pad40[0x30];
    Vec3 pos;
    char pad7C[0x44];
    Vec3 center;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
} Camera;

typedef struct Vertex {
    float s, t, q;
    int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern unsigned int D_001E5374;
extern int D_001FF7F8[];
extern Definition D_0020C190[];
extern int D_00284B40[];
extern int D_00289388[];
extern int D_00289390[];
extern int D_002893A8[];
extern int D_002893B0[];
extern int D_002893B8[];

extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_091680(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern Camera *func_092038(unsigned int slot, int alternate);
extern void func_092060(int *width, int *height, int texture);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void SetColor(Vertex *out, unsigned int color)
{
    out->r = (color & 0xFF) * 0.5f;
    out->g = ((color & 0xFF00) >> 8) * 0.5f;
    out->b = ((color & 0xFF0000) >> 16) * 0.5f;
    out->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void Align(int size)
{
    int mask = size - 1;
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E5374 & (1 << view)) {
            int start = D_00289388[view];
            int aligned = (start + mask) & ~mask;

            D_00289388[view] = aligned;
            D_00289390[view] -= aligned - start;
        }
    }
}

static inline void Submit(int count, int total, unsigned int state)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E5374 & (1 << view)) {
            int start = D_00289388[view];
            int bytes = total * D_001FF7F8[(state >> 2) & 15];

            D_00289388[view] = start + bytes;
            D_00289390[view] -= bytes;
            D_002893A8[view] = 0;
            D_002893B0[view] = 0;
            D_002893B8[view] = -1;
            func_091680(start, count, state, 0, 0, 0, view);
        }
    }
}

void func_149920(List *list)
{
    int width;
    int height;
    unsigned int corner;
    Vertex *out;
    Vertex *end;
    Camera *camera;
    Block *block;

    func_092060(&width, &height, D_00284B40[7]);
    corner = width | (height << 16);
    Align(D_001FF7F8[11]);
    out = (Vertex *)D_00289388[0];
    end = out + (unsigned int)D_00289390[0] / sizeof(Vertex);
    camera = func_092038(0, 0);
    block = list->first;
    {
        float center_x = camera->center.x;
        float center_y = camera->center.y;
        float center_z = camera->center.z;
        float clip_x = camera->clip_x;
        float clip_y = camera->clip_y;
        float scale_x = camera->scale_x;
        float scale_y = camera->scale_y;
        float m00 = camera->m[0][0];
        float m01 = camera->m[0][1];
        float m02 = camera->m[0][2];
        float m03 = camera->m[0][3];
        float m10 = camera->m[1][0];
        float m11 = camera->m[1][1];
        float m12 = camera->m[1][2];
        float m13 = camera->m[1][3];
        float m20 = camera->m[2][0];
        float m21 = camera->m[2][1];
        float m22 = camera->m[2][2];
        float m23 = camera->m[2][3];
        float m30 = camera->m[3][0];
        float m31 = camera->m[3][1];
        float m32 = camera->m[3][2];
        float m33 = camera->m[3][3];
        float eye_x = camera->pos.x;
        float eye_y = camera->pos.y;
        float eye_z = camera->pos.z;
        while (block != 0) {
            Instance *p = block->instances;
            Instance *last = p + block->count;

            do {
                Definition *definition = &D_0020C190[p->kind];
                float ox = p->pos.x;
                float oy = p->pos.y;
                float oz = p->pos.z;
                float dx = eye_x - ox;
                float dy = eye_y - oy;
                float dz = eye_z - oz;
                float distance = Sqrt(dx * dx + dy * dy + dz * dz);

                p->distance = distance;
                if (!(distance > 30.0f)) {
                    unsigned int count = definition->count;
                    unsigned int color;
                    float size, size_step, offset, offset_step;
                    float ax, ay, az;

                    if ((unsigned int)(end - out) < count * 2)
                        break;
                    size_step = definition->size_step;
                    size = definition->size;
                    if (distance > 20.0f) {
                        float fade = 1.0f - (distance - 20.0f) * 0.1f;

                        size_step *= fade;
                        size *= fade;
                    }
                    offset_step = definition->offset_step;
                    color = definition->color;
                    offset = definition->offset;
                    ax = p->axis.x;
                    ay = p->axis.y;
                    az = p->axis.z;
                    for (;;) {
                        float px = ox + ax * offset;
                        float py = oy + ay * offset;
                        float pz = oz + az * offset;
                        int x0, y0, x1, y1, depth;
                        Vertex *v;

                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                            float x = px * m00 + py * m10 + pz * m20 + m30;
                            float y = px * m01 + py * m11 + pz * m21 + m31;
                            float z = px * m02 + py * m12 + pz * m22 + m32;
                            float w = px * m03 + py * m13 + pz * m23 + m33;
                            float inv, radius, nx, ny, nz, rx, ry, cx, cy, cz, over_x, over_y;

                            if (w < size)
                                goto next;
                            inv = 1.0f / w;
                            nx = x * inv;
                            ny = y * inv;
                            nz = z * inv;
                            radius = size * inv;
                            rx = scale_x * radius;
                            ry = scale_y * radius;
                            cx = center_x + nx;
                            cy = center_y + ny;
                            cz = center_z + nz;
                            over_x = fabsf(nx) - rx;
                            over_y = fabsf(ny) - ry;
                            x0 = cx - rx;
                            y0 = cy - ry;
                            x1 = cx + rx;
                            y1 = cy + ry;
                            depth = cz;
                            if (over_x > clip_x || over_y > clip_y)
                                goto next;
                        } while (0);
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 24 of 580 words differ */
                            out[0].s = 0.0f;
                            out[0].t = 0.0f;
                            out[0].w = 1.0f;
                            out[0].x = x0;
                            out[0].y = y0;
                            out[0].z = depth;
                            SetColor(&out[0], color);
                        } while (0);
                        v = &out[1];
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 39 of 580 words differ */

                            v->s = corner & 0xFFFF;
                            v->t = (corner >> 16) & 0xFFFF;
                            v->q = 1.0f;

                            SetColor(v, color);
                            v->x = x1;
                            v->y = y1;
                            v->z = depth;
                            v->w = 1.0f;
                        } while (0);
                        out += 2;
                    next:
                        if (--count == 0)
                            break;
                        size += size_step;
                        offset += offset_step;
                    }
                }
            } while (++p != last);
            block = block->next;
        }
    }
    {
        int count = out - (Vertex *)D_00289388[0];
        int total = count;

        if (count != 0)
            Submit(count, total, (D_00284B40[7] << 16) | 0x80007044);
    }
}
