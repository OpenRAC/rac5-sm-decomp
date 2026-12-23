/* RAC5 role
 * Symbol: func_10A350
 * Name: DrawStreakParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every block of the group
 *   it first limits the particle count to the room left in the vertex buffer.
 *   Each particle is aged by its own step and is replaced by the last one of
 *   the block when its time passes zero; otherwise it moves on a rotating
 *   circle around the axis, blends its color, grows and is turned into the
 *   world by its matrix. The motion since the last frame gives the direction
 *   and length of a streak, which is projected with the view, rejected when it
 *   is too near or outside the limits, and written as six strip vertices. The
 *   block count is updated and the number of vertices written is returned.
 * Evidence: The body is installed with a particle size of 0x4C by
 *   LEVEL_04:0x106C88 through LEVEL_04:0x099A40. func_132158 blends two packed
 *   colors, func_137108 transforms a point and func_136FD0 a vector by the
 *   matrix of the particle. The effect that spawns these particles is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x10A350; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x10A350 */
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
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float m[4][4];
    Vec4 right;
    Vec4 up;
    char pad_60[0x60];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    View *view;
    unsigned short width;
    unsigned short height;
} Context;

typedef struct Matrix Matrix;

typedef struct {
    Vec3 position;
    Matrix *matrix;
    float radius_y;
    float radius_z;
    float age;
    float age_step;
    float rise;
    float length;
    float length_step;
    float thickness;
    float thickness_step;
    float sine;
    float cosine;
    unsigned int color_from;
    unsigned int color_to;
    float blend;
    float blend_step;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *data;
    unsigned short first;
    unsigned short count;
} Block;

extern float sqrtf(float x);
extern float fabsf(float x);
extern unsigned int func_132158(unsigned int a, unsigned int b, float t);
extern void func_136FD0(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_137108(Vec3 *out, const Matrix *matrix, const Vec3 *v);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec3 *v, float x, float y, float z)
{
    return v->x * x + v->y * y + v->z * z;
}

static inline void Rotate(float *y, float *z, float sine, float cosine)
{
    *y = cosine * *y - sine * *z;
    *z = cosine * *z + sine * *y;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

#define SET_TEXTURE(v, uv)                                       \
    (v)->s = (float)((uv) & 0xFFFF);                             \
    (v)->t = (float)(((uv) >> 16) & 0xFFFF);                     \
    (v)->q = 1.0f

#define SET_COLOR(v, color)                                      \
    (v)->r = (float)((color) & 0xFF) * 0.5f;                     \
    (v)->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;            \
    (v)->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;         \
    (v)->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f

#define SET_POSITION(v, px, py, pz)                              \
    (v)->x = (px);                                               \
    (v)->y = (py);                                               \
    (v)->z = (pz);                                               \
    (v)->w = 1.0f

#define SET_VERTEX(vertex, uv, color, px, py, pz)                \
    do {                                                         \
        Vertex *v = (vertex);                                    \
                                                                 \
        SET_TEXTURE(v, uv);                                      \
        SET_COLOR(v, color);                                     \
        SET_POSITION(v, px, py, pz);                             \
    } while (0)

#define SET_CLEAR_VERTEX(vertex, uv, px, py, pz)                 \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 39 of 914 words differ */ \
        Vertex *v = (vertex);                                    \
                                                                 \
        SET_TEXTURE(v, uv);                                      \
        v->r = 0.0f;                                             \
        v->g = 0.0f;                                             \
        v->b = 0.0f;                                             \
        v->a = 0.0f;                                             \
        SET_POSITION(v, px, py, pz);                             \
    } while (0)

#define SET_CLEAR_VERTEX_BEFORE(vertex, uv, px, py, pz)          \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 41 of 914 words differ */ \
        Vertex *v = (vertex);                                    \
                                                                 \
        SET_TEXTURE(v - 1, uv);                                  \
        v[-1].r = 0.0f;                                          \
        v[-1].g = 0.0f;                                          \
        v[-1].b = 0.0f;                                          \
        v[-1].a = 0.0f;                                          \
        SET_POSITION(v - 1, px, py, pz);                         \
    } while (0)

int func_10A350(Vertex *vertices, int capacity, Block *group, Context *context)
{
    Vec3 position;
    Vec3 motion;
    Vertex *end = vertices + capacity;
    unsigned int uv1 = context->height << 16;
    unsigned int uv2 = context->width;
    unsigned int uv3 = context->width | (context->height << 16);
    View *view = context->view;
    float right_x = view->right.x;
    float right_y = view->right.y;
    float right_z = view->right.z;
    float up_x = view->up.x;
    float up_y = view->up.y;
    float up_z = view->up.z;
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float limit_x = view->limit_x;
    float limit_y = view->limit_y;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m02 = view->m[0][2];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m12 = view->m[1][2];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m22 = view->m[2][2];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m32 = view->m[3][2];
    float m33 = view->m[3][3];
    Vertex *out = vertices;
    Block *block;

    for (block = group->next; block != group; block = block->next) {
        int room = end - out;
        Particle *particle;
        Particle *last;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        particle = block->data + block->first;
        last = particle + block->count;
        do {
            unsigned int color;
            float sine;
            float cosine;
            float distance;
            float inverse;
            float along_up;
            float along_right;
            float length;
            float thickness;
            float x, y, z, w;
            float inverse_w;
            float screen_x, screen_y, screen_z;
            float screen_length, screen_thickness;
            float ax, ay, bx, by;
            float extent_x, extent_y;
            float left, right, top, bottom;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;

            particle->age += particle->age_step;
            if (particle->age > 0.0f) {
                last--;
                *particle = *last;
                continue;
            }
            position.x = -particle->rise * (particle->age * particle->age);
            position.y = particle->position.y + particle->radius_y;
            position.z = particle->position.z + particle->radius_z;
            sine = particle->sine;
            cosine = particle->cosine;
            Rotate(&position.y, &position.z, sine, cosine);
            Rotate(&particle->radius_y, &particle->radius_z, sine, cosine);
            Subtract(&motion, &position, &particle->position);
            Copy(&particle->position, &position);
            color = func_132158(particle->color_from, particle->color_to, particle->blend += particle->blend_step);
            particle->length += particle->length_step;
            particle->thickness += particle->thickness_step;
            func_137108(&position, particle->matrix, &position);
            func_136FD0(&motion, particle->matrix, &motion);
            distance = Sqrt(LengthSquared(&motion));
            inverse = 1.0f / distance;
            along_right = inverse * Dot(&motion, right_x, right_y, right_z);
            along_up = inverse * Dot(&motion, up_x, up_y, up_z);
            length = particle->length * distance;
            thickness = particle->thickness * distance;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                x = position.x * m00 + position.y * m10 + position.z * m20 + m30;
                y = position.x * m01 + position.y * m11 + position.z * m21 + m31;
                z = position.x * m02 + position.y * m12 + position.z * m22 + m32;
                w = position.x * m03 + position.y * m13 + position.z * m23 + m33;
                if (w < (thickness < length ? length : thickness))
                    goto next;
                inverse_w = 1.0f / w;
                screen_length = length * inverse_w;
                screen_thickness = thickness * inverse_w;
                screen_x = x * inverse_w;
                screen_y = y * inverse_w;
                screen_z = z * inverse_w;
                ax = along_right * (scale_x * screen_length);
                ay = along_up * (scale_y * screen_length);
                bx = along_up * (scale_x * screen_thickness);
                by = along_right * (scale_y * screen_thickness);
                extent_x = fabsf(screen_x) - fabsf(ax) - fabsf(bx);
                extent_y = fabsf(screen_y) - fabsf(ay) - fabsf(by);
                left = center_x + screen_x - ax;
                right = center_x + screen_x + ax;
                top = center_y + screen_y - ay;
                bottom = center_y + screen_y + ay;
                x0 = (int)(left - bx);
                y0 = (int)(top + by);
                x1 = (int)(left + bx);
                y1 = (int)(top - by);
                x2 = (int)(right - bx);
                y2 = (int)(bottom + by);
                x3 = (int)(right + bx);
                y3 = (int)(bottom - by);
                depth = (int)(center_z + screen_z);
                if (extent_x > limit_x || extent_y > limit_y)
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 32 of 914 words differ */
                SET_CLEAR_VERTEX_BEFORE(out + 1, 0, (float)x0, (float)y0, (float)depth);
                SET_VERTEX(out + 1, 0, color, (float)x0, (float)y0, (float)depth);
                SET_VERTEX(out + 2, uv1, color, (float)x1, (float)y1, (float)depth);
                SET_VERTEX(out + 3, uv2, color, (float)x2, (float)y2, (float)depth);
                SET_VERTEX(out + 4, uv3, color, (float)x3, (float)y3, (float)depth);
                SET_CLEAR_VERTEX(out + 5, uv3, (float)x3, (float)y3, (float)depth);
                out += 6;
            } while (0);
        next:
            particle++;
        } while (particle != last);
        block->count = last - (block->data + block->first);
    }
    return out - vertices;
}
