/* RAC5 role
 * Symbol: func_1B3888
 * Name: DrawShieldPatchParticles
 * Kind: inferred
 * Subsystem: Moby / ShieldBubble
 * Confidence: medium
 * Behavior: Particle callback that writes six vertices for every living
 *   particle of a ring of particle blocks and returns the number of vertices.
 *   Each frame adds one to the age of a particle, and a dead one is replaced
 *   by the last of its block. A living one is drawn as a card at its offset
 *   from the object, facing along that offset; the card grows with the sine of
 *   its age, moves toward the center of the object and blends from its first
 *   to its second color. The particle count of a block is limited to the
 *   vertices that are left.
 * Evidence: func_123C30 turns the offset by the object matrix into the
 *   normal, func_124EF8 builds the two axes of the card with the camera axes
 *   of the view as reference, func_124488 and func_122C98 scale them, and
 *   func_123D68 gives the position. The accepted setup function of the shield
 *   bubble registers it as a particle system with 48-byte records. The
 *   callback has the parameters of the UpdateAndTesselate functions of
 *   OpenRAC/rac-sac-decomp.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B3888; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B3888 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    float s, t, q;
    int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    const Matrix *matrix;
    Vec3 offset;
    Vec3 size;
    int pad1C;
    float time;
    float life;
    unsigned int color_start;
    unsigned int color_end;
} Particle;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[4][4];
    Vec3 right;
    float pad4C;
    Vec3 up;
} View;

typedef struct {
    const View *view;
} Context;

extern float sinf(float x);
extern void func_123C30(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern void func_124EF8(Vec3 *right, Vec3 *up, const Vec3 *normal, const Vec3 *up_axis, const Vec3 *side_axis);
extern void func_123D68(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern void func_124488(Vec3 *right, Vec3 *up, Vec3 *forward, float x, float y, float z);
extern void func_122C98(Basis *out, const Basis *a, const Basis *b);

/* The macros below write one part of a vertex. */
#define SET_TEXTURE(vertex, s_, t_) \
    (vertex)->s = (s_); \
    (vertex)->t = (t_); \
    (vertex)->q = 1.0f;

#define CLEAR_COLOR(vertex) \
    (vertex)->red = 0.0f; \
    (vertex)->green = 0.0f; \
    (vertex)->blue = 0.0f; \
    (vertex)->alpha = 0.0f;

#define SET_COLOR(vertex, color_) \
    (vertex)->red = ((color_) & 0xFF) * 0.5f; \
    (vertex)->green = (((color_) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->blue = (((color_) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->alpha = (((color_) & 0xFF000000) >> 24) * 0.5f;

#define SET_POSITION(vertex, x_, y_, z_) \
    (vertex)->x = (x_); \
    (vertex)->y = (y_); \
    (vertex)->z = (z_); \
    (vertex)->w = 1.0f;

static inline unsigned int BlendColor(unsigned int from, unsigned int to, float t)
{
    float rest = 1.0f - t;
    int red = (from & 0xFF) * rest + (to & 0xFF) * t;
    int green = ((from >> 8) & 0xFF) * rest + ((to >> 8) & 0xFF) * t;
    int blue = ((from >> 16) & 0xFF) * rest + ((to >> 16) & 0xFF) * t;
    int alpha = ((from >> 24) & 0xFF) * rest + ((to >> 24) & 0xFF) * t;

    return (alpha << 24) | (blue << 16) | (green << 8) | red;
}

static inline void ScaleTo(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    const float *from = &v->x;

    out->x = from[0];
    out->y = from[1];
    out->z = from[2];
}

static inline void BuildBasis(Basis *out, const Vec3 *normal, const View *view)
{
    Vec3 *forward;

    func_124EF8(&out->right, &out->up, normal, &view->up, &view->right);
    forward = &out->forward;
    Copy(forward, normal);
}

static inline void SetScale(Basis *out, const Vec3 *size)
{
    func_124488(&out->right, &out->up, &out->forward, size->x, size->y, size->z);
}

int func_1B3888(Vertex *vertices, int capacity, Block *head, const Context *context)
{
    Vertex *out = vertices;
    Vertex *limit = vertices + capacity;
    Block *block;

    for (block = head->next; block != head; block = block->next) {
        Particle *particle;
        Particle *end;
        int room = limit - out;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        particle = block->particles + block->first;
        end = particle + block->count;
        do {
            particle->time += 1.0f;
            if (particle->time >= particle->life) {
                end--;
                *particle = *end;
            } else {
                float t = particle->time / particle->life;
                float grow = sinf(t * 90.0f * 3.1415927f / 180.0f);
                unsigned int color = BlendColor(particle->color_start, particle->color_end, t);
                Basis basis;
                Vec3 position;
                Vec3 normal;
                Basis scale;
                float right_x, right_y, right_z;
                float up_x, up_y, up_z;
                float left_x, left_y, left_z;
                float far_x, far_y, far_z;
                float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
                float first_s, first_t;

                ScaleTo(&position, &particle->offset, 1.0f - t);
                func_123C30(&normal, particle->matrix, &particle->offset);
                BuildBasis(&basis, &normal, context->view);
                func_123D68(&position, particle->matrix, &position);
                SetScale(&scale, &particle->size);
                func_122C98(&basis, &basis, &scale);
                right_x = basis.right.x * grow;
                right_y = basis.right.y * grow;
                right_z = basis.right.z * grow;
                left_x = position.x - right_x;
                left_y = position.y - right_y;
                left_z = position.z - right_z;
                up_x = basis.up.x * grow;
                up_y = basis.up.y * grow;
                up_z = basis.up.z * grow;
                far_x = position.x + right_x;
                far_y = position.y + right_y;
                far_z = position.z + right_z;
                x0 = left_x - up_x;
                y0 = left_y - up_y;
                z0 = left_z - up_z;
                x2 = far_x - up_x;
                y2 = far_y - up_y;
                z2 = far_z - up_z;
                x3 = far_x + up_x;
                y3 = far_y + up_y;
                z3 = far_z + up_z;
                x1 = left_x + up_x;
                y1 = left_y + up_y;
                z1 = left_z + up_z;
                first_s = 0.0f;
                first_t = 0.0f;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 40 of 708 words differ */
                    Vertex *second;
                    Vertex *vertex;

                    /* The strip starts with a transparent vertex. */
                    SET_TEXTURE(out, first_s, first_t)
                    CLEAR_COLOR(out)
                    SET_POSITION(out, x0, y0, z0)

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 12 of 708 words differ */
                        second = out + 1;
                        SET_TEXTURE(second, first_s, first_t)
                        SET_COLOR(second, color)
                        SET_POSITION(second, x0, y0, z0)
                    } while (0);

                    vertex = out + 2;
                    SET_TEXTURE(&out[2], first_s, 1.0f)
                    SET_COLOR(vertex, color)
                    SET_POSITION(vertex, x1, y1, z1)

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                        vertex = out + 3;
                        SET_TEXTURE(&out[3], 1.0f, first_t)
                        SET_COLOR(vertex, color)
                        SET_POSITION(vertex, x2, y2, z2)
                    } while (0);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 81 of 708 words differ */
                        vertex = out + 4;
                        SET_TEXTURE(&out[4], 1.0f, 1.0f)
                        SET_COLOR(vertex, color)
                        SET_POSITION(vertex, x3, y3, z3)
                    } while (0);
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 11 of 708 words differ */
                        SET_TEXTURE(&out[5], 1.0f, 1.0f)
                        CLEAR_COLOR(&out[5])
                        SET_POSITION(&out[5], x3, y3, z3)
                    } while (0);
                    out += 6;
                } while (0);
                particle++;
            }
        } while (particle != end);
        block->count = end - (block->particles + block->first);
    }
    return out - vertices;
}
