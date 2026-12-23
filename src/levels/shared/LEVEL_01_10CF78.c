/* RAC5 role
 * Symbol: func_10CF78
 * Name: UpdateAndTessellateBouncingSprites
 * Kind: descriptive
 * Subsystem: Particles / Update and vertex output
 * Confidence: high
 * Behavior: Steps every particle of a group and writes six screen-space
 *   strip vertices for each one that is visible; returns the number of
 *   vertices written. A particle whose time passes 1 is dropped. For a live
 *   one the turn angle is advanced and wrapped, the position moves by the
 *   velocity, and size and colour are blended between their start and end
 *   values. A particle that reaches its floor height is put on the floor and
 *   its velocity gets a random turn scaled by its speed and bounce factor. The
 *   drawn position can be moved toward the view by a fixed distance. When the
 *   output has no room for a block, the count of the block is cut to what
 *   fits.
 * Evidence: The accepted registration function at 0x10E0E0 passes this
 *   address with a particle size of 0x44 bytes. The vertex layout is the one
 *   of the accepted LEVEL_01:0x105050 and the group record is the one used by
 *   the sibling functions at 0x1091B8 and 0x10E318.
 *   SparkSprite_UpdateAndTesselate in OpenRAC/rac-sac-decomp has the same
 *   parameter list. The names of the lift, floor and bounce fields follow from
 *   their use only.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x10CF78, LEVEL_02.REL + 0x1132C0,
 *   LEVEL_03.REL + 0x10AC40 and 5 more placements of this source; 8 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x10CF78 */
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
    Vec3 pos;
    Vec3 velocity;
    float time;
    float rate;
    float angle;
    float spin;
    float start_size;
    float end_size;
    unsigned int start_color;
    unsigned int end_color;
    float lift;
    float floor;
    float bounce;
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
    char pad40[0x30];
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

extern float fabsf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern float sinf(float x);
extern float cosf(float x);
extern int rand(void);

#define DROP(p, first, end)     \
    {                           \
        if (p == first) {       \
            first++;            \
            p++;                \
        } else {                \
            end--;              \
            *p = *end;          \
        }                       \
    }

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + (float)rand() * 4.656612873077393e-10f * range;
}

static __inline__ float WrapAngle(float angle)
{
    float wrapped = fmodf(angle, 6.2831854820251465f);

    if (wrapped < -3.1415927410125732f)
        wrapped += 6.2831854820251465f;
    else if (wrapped >= 3.1415927410125732f)
        wrapped -= 6.2831854820251465f;
    return wrapped;
}

static __inline__ unsigned int MixColors(unsigned int a, unsigned int b, float t)
{
    float s = 1.0f - t;
    int c0 = (int)((a & 0xFF) * s + (b & 0xFF) * t);
    int c1 = (int)(((a >> 8) & 0xFF) * s + ((b >> 8) & 0xFF) * t);
    int c2 = (int)(((a >> 16) & 0xFF) * s + ((b >> 16) & 0xFF) * t);
    int c3 = (int)(((a >> 24) & 0xFF) * s + ((b >> 24) & 0xFF) * t);

    return (c3 << 24) | (c2 << 16) | (c1 << 8) | c0;
}

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

#define SET_VERTEX(vertex, uv, color, px, py, pz)      \
    do {                                               \
        Vertex *out = (vertex);                        \
        out->u = (uv) & 0xFFFF;                        \
        out->v = ((uv) >> 16) & 0xFFFF;                \
        out->q = 1.0f;                                 \
        out->r = ((color) & 0xFF) * 0.5f;              \
        out->g = (((color) & 0xFF00) >> 8) * 0.5f;     \
        out->b = (((color) & 0xFF0000) >> 16) * 0.5f;  \
        out->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        out->x = (px);                                 \
        out->y = (py);                                 \
        out->z = (pz);                                 \
        out->w = 1.0f;                                 \
    } while (0)

int func_10CF78(Vertex *out, int capacity, Block *group, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    View *view = setup->view;
    unsigned int uv_right = PackUv(setup->u, 0);
    unsigned int uv_bottom = PackUv(0, setup->v);
    unsigned int uv_corner = PackUv(setup->u, setup->v);
    float center_x, center_y, center_z;
    float width, height;
    float scale_x, scale_y;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Block *block;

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
            float radius;
            float sine, cosine;
            unsigned int color;
            Vec3 pos;

            p->time += p->rate;
            if (p->time > 1.0f) {
                DROP(p, first, end)
                continue;
            }
            p->angle += p->spin;
            p->angle = WrapAngle(p->angle);
            Add(&p->pos, &p->velocity);
            radius = p->start_size + (p->end_size - p->start_size) * p->time;
            color = MixColors(p->start_color, p->end_color, p->time);
            if (p->floor > -100000.0f && p->pos.y <= p->floor) {
                float speed;
                float heading;

                p->pos.y = p->floor;
                speed = Length(&p->velocity) * p->bounce;
                p->velocity.y = 0.0f;
                heading = RandomRange(-3.1415927410125732f, 3.1415927410125732f);
                p->velocity.x += sinf(heading) * speed;
                p->velocity.y += cosf(heading) * speed;
            }
            Copy(&pos, &p->pos);
            if (p->lift != 0.0f) {
                Vec3 toward;

                Subtract(&toward, &setup->view->eye, &pos);
                SetLength(&toward, p->lift);
                Add(&pos, &toward);
            }
            cosine = cosf(p->angle);
            sine = sinf(p->angle);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float px = pos.x * m00 + pos.y * m10 + pos.z * m20 + m30;
                float py = pos.x * m01 + pos.y * m11 + pos.z * m21 + m31;
                float pz = pos.x * m02 + pos.y * m12 + pos.z * m22 + m32;
                float w = pos.x * m03 + pos.y * m13 + pos.z * m23 + m33;
                float inverse;
                float size;
                float size_x, size_y;
                float right_x, right_y;
                float up_x, up_y;
                float edge_x, edge_y;
                float sx, sy, sz;

                if (w < radius)
                    goto next;
                inverse = 1.0f / w;
                sx = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                size = radius * inverse;
                size_x = scale_x * size;
                size_y = scale_y * size;
                right_x = cosine * size_x;
                up_x = sine * size_x;
                right_y = sine * size_y;
                up_y = cosine * size_y;
                edge_x = fabsf(sx) - fabsf(right_x) - fabsf(up_x);
                edge_y = fabsf(sy) - fabsf(right_y) - fabsf(up_y);
                x0 = (int)(center_x + sx - right_x - up_x);
                y0 = (int)(center_y + sy - right_y + up_y);
                x1 = (int)(center_x + sx - right_x + up_x);
                y1 = (int)(center_y + sy - right_y - up_y);
                x2 = (int)(center_x + sx + right_x - up_x);
                y2 = (int)(center_y + sy + right_y + up_y);
                x3 = (int)(center_x + sx + right_x + up_x);
                y3 = (int)(center_y + sy + right_y - up_y);
                depth = (int)(center_z + sz);
                if (width < edge_x || height < edge_y)
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 17 of 1113 words differ */
                Vertex *v = vertex;

                SET_VERTEX(v + 0, 0u, 0u, x0, y0, depth);
                SET_VERTEX(v + 1, 0u, color, x0, y0, depth);
                SET_VERTEX(v + 2, uv_bottom, color, x1, y1, depth);
                SET_VERTEX(v + 3, uv_right, color, x2, y2, depth);
                SET_VERTEX(v + 4, uv_corner, color, x3, y3, depth);
                SET_VERTEX(v + 5, uv_corner, 0u, x3, y3, depth);
            } while (0);
            vertex += 6;
        next:
            p++;
        } while (p != end);
        block->count = end - first;
        block->first = first - block->particles;
    }
    return vertex - out;
}
