/* RAC5 role
 * Symbol: func_12D2B0
 * Name: UpdateAndWriteStreakQuads
 * Kind: descriptive
 * Subsystem: Graphics / Particle geometry
 * Confidence: high
 * Behavior: Advances the particles of a list of blocks by one step and
 *   writes six screen-space strip vertices for each one that is visible,
 *   returning the number of vertices written. A particle whose life is below
 *   zero is removed by raising the start of the run or by copying the last
 *   particle over it. The others lose life at their own rate, get gravity and
 *   a share of the level wind that depends on their age, move, and are drawn
 *   as quads stretched along the motion seen from the eye.
 * Evidence: The particle fields agree with the emitter LEVEL_15:0x12C008,
 *   the view record, block list and vertex layout with the accepted sprite
 *   writer LEVEL_01:0x1091B8. The vector at offset 0x44060 of D_002A8B58 is
 *   added to every velocity; that it is wind is inferred from this use. No
 *   caller was found in the module.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x12D2B0, LEVEL_21.REL + 0x12D2B0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x12D2B0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u;
    float v;
    float q;
    int pad0C;
    float r, g, b, a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    char pad00[0x20];
    float gravity;
    float stretch;
    char pad28[4];
    float wind_growth;
    float wind_start;
} Settings;

typedef struct {
    float life;
    float rate;
    Vec3 pos;
    Vec3 velocity;
    unsigned int color;
    float size;
    Settings *settings;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    Vec3 right;
    int pad4C;
    Vec3 up;
    char pad5C[0x14];
    Vec3 eye;
    char pad7C[0x44];
    Vec3 center;
    float width;
    float height;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    View *view;
    unsigned short u;
    unsigned short v;
} Setup;

typedef struct {
    char pad00000[0x44060];
    Vec3 wind;
} Level;

extern Level D_002A8B58;

extern float fabsf(float x);
extern float sqrtf(float x);

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

#define SET_VERTEX(vertex, uv, color, px, py, pz)                  \
    do {                                                           \
        Vertex *out = (vertex);                                    \
        out->u = (uv) & 0xFFFF;                                    \
        out->v = ((uv) >> 16) & 0xFFFF;                            \
        out->q = 1.0f;                                             \
        out->r = ((color) & 0xFF) * 0.5f;                          \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;                 \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;              \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f;            \
        out->x = (px);                                             \
        out->y = (py);                                             \
        out->z = (pz);                                             \
        out->w = 1.0f;                                             \
    } while (0)

int func_12D2B0(Vertex *out, int capacity, Block *group, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    View *view = setup->view;
    Level *level = &D_002A8B58;
    unsigned int uv_right = PackUv(setup->u, 0);
    unsigned int uv_bottom = PackUv(0, setup->v);
    unsigned int uv_corner = PackUv(setup->u, setup->v);
    float right_x, right_y, right_z;
    float up_x, up_y, up_z;
    float eye_x, eye_y, eye_z;
    float wind_x, wind_y, wind_z;
    float center_x, center_y, center_z;
    float width, height;
    float scale_x, scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Block *block;

    right_x = view->right.x;
    right_y = view->right.y;
    right_z = view->right.z;
    up_x = view->up.x;
    up_y = view->up.y;
    up_z = view->up.z;
    eye_x = view->eye.x;
    eye_y = view->eye.y;
    eye_z = view->eye.z;
    wind_x = level->wind.x;
    wind_y = level->wind.y;
    wind_z = level->wind.z;
    center_x = view->center.x;
    center_y = view->center.y;
    center_z = view->center.z;
    width = view->width;
    height = view->height;
    scale_x = view->scale_x;
    scale_y = view->scale_y;
    m00 = view->matrix[0];
    m01 = view->matrix[1];
    m02 = view->matrix[2];
    m03 = view->matrix[3];
    m10 = view->matrix[4];
    m11 = view->matrix[5];
    m12 = view->matrix[6];
    m13 = view->matrix[7];
    m20 = view->matrix[8];
    m21 = view->matrix[9];
    m22 = view->matrix[10];
    m23 = view->matrix[11];
    m30 = view->matrix[12];
    m31 = view->matrix[13];
    m32 = view->matrix[14];
    m33 = view->matrix[15];
    for (block = group->next; block != group; block = block->next) {
        int room = limit - vertex;
        Particle *first;
        Particle *p;
        Particle *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->particles + block->first;
        end = first + block->count;
        p = first;
        do {
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            float life, age;
            float vx, vy, vz;
            float x, y, z;
            float to_x, to_y, to_z;
            float cross_x, cross_y, cross_z;
            float square;
            float size;
            float drift;
            unsigned int color;
            Settings *settings;
            Vec3 *pos;

            life = p->life;
            if (life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    end--;
                    *p = *end;
                }
                continue;
            }
            settings = p->settings;
            p->life = life - p->rate;
            age = 1.0f - life;
            size = p->size * life;
            drift = settings->wind_start + settings->wind_growth * age;
            p->velocity.y -= settings->gravity;
            vx = p->velocity.x + wind_x * drift;
            vy = p->velocity.y + wind_y * drift;
            vz = p->velocity.z + wind_z * drift;
            pos = &p->pos;
            x = pos->x + vx;
            y = pos->y + vy;
            z = pos->z + vz;
            pos->x = x;
            pos->y = y;
            pos->z = z;
            to_x = x - eye_x;
            to_y = y - eye_y;
            to_z = z - eye_z;
            cross_x = to_y * vz - to_z * vy;
            cross_y = to_z * vx - to_x * vz;
            cross_z = to_x * vy - to_y * vx;
            square = cross_x * cross_x + cross_y * cross_y + cross_z * cross_z;
            if (square >= 0.00048828125f) {
                float inverse_distance = 1.0f / Sqrt(to_x * to_x + to_y * to_y + to_z * to_z);
                float length = Sqrt(square);
                float inverse_length = 1.0f / length;
                float axis_x = inverse_length * (cross_x * right_x + cross_y * right_y + cross_z * right_z);
                float axis_y = inverse_length * (cross_x * up_x + cross_y * up_y + cross_z * up_z);
                float stretch = length * inverse_distance * settings->stretch;

                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
                    float px = x * m00 + y * m10 + z * m20 + m30;
                    float py = x * m01 + y * m11 + z * m21 + m31;
                    float pz = x * m02 + y * m12 + z * m22 + m32;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inverse;
                    float side;
                    float reach;
                    float side_width, reach_width;
                    float side_height, reach_height;
                    float side_x, side_y;
                    float reach_x, reach_y;
                    float edge_x, edge_y;
                    float left, right, top, bottom;
                    float sx, sy, sz;

                    if (w < (stretch < size ? size : stretch))
                        goto next;
                    inverse = 1.0f / w;
                    sx = px * inverse;
                    sy = py * inverse;
                    sz = pz * inverse;
                    side = size * inverse;
                    reach = stretch * inverse;
                    side_width = scale_x * side;
                    side_height = scale_y * side;
                    reach_width = scale_x * reach;
                    reach_height = scale_y * reach;
                    side_x = axis_x * side_width;
                    side_y = axis_y * side_height;
                    reach_x = axis_y * reach_width;
                    reach_y = axis_x * reach_height;
                    edge_x = fabsf(sx) - fabsf(side_x) - fabsf(reach_x);
                    left = center_x + sx - side_x;
                    top = center_y + sy - side_y;
                    edge_y = fabsf(sy) - fabsf(side_y) - fabsf(reach_y);
                    right = center_x + sx + side_x;
                    bottom = center_y + sy + side_y;
                    x0 = (int)(left - reach_x);
                    y0 = (int)(top + reach_y);
                    x1 = (int)(left + reach_x);
                    y1 = (int)(top - reach_y);
                    x2 = (int)(right - reach_x);
                    y2 = (int)(bottom + reach_y);
                    x3 = (int)(right + reach_x);
                    y3 = (int)(bottom - reach_y);
                    depth = (int)(center_z + sz);
                    if (width < edge_x || height < edge_y)
                        goto next;
                } while (0);
                color = p->color;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 63 of 937 words differ */
                    Vertex *v = vertex;

                    SET_VERTEX(v + 0, 0u, 0u, x0, y0, depth);
                    SET_VERTEX(v + 1, 0u, color, x0, y0, depth);
                    SET_VERTEX(v + 2, uv_bottom, color, x1, y1, depth);
                    SET_VERTEX(v + 3, uv_right, color, x2, y2, depth);
                    SET_VERTEX(v + 4, uv_corner, color, x3, y3, depth);
                    SET_VERTEX(v + 5, uv_corner, 0u, x3, y3, depth);
                } while (0);
                vertex += 6;
            }
        next:
            p++;
        } while (p != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
    return vertex - out;
}
