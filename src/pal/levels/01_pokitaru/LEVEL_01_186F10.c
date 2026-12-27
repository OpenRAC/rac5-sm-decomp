/* RAC5 role
 * Symbol: func_186F10
 * Name: DrawBeamSparks
 * Kind: descriptive
 * Subsystem: Weapons / Laser tracer particles
 * Confidence: high
 * Behavior: Steps and draws the sparks that travel along a beam. Every spark
 *   follows a target point that moves forward on the beam axis until it
 *   reaches the front of the beam: a spark far from its target is pulled back
 *   and slowed, a near one gets a small random push. A spark whose life is
 *   below zero or that is more than 6 units away from the axis is replaced by
 *   the last one of its block. The others are written as six vertices of a
 *   streak that lies along their velocity and faces the camera; sparks near
 *   the end of their life fade out.
 * Evidence: The accepted LEVEL_01:0x1882B0 registers this function for
 *   52-byte records, rand and the 127773, 16807 and 2836 constants form the
 *   random sequence, func_121A28 builds the push direction around the beam
 *   axis, and the vertices use the same record as the other particle draw
 *   callbacks. The return value is the number of vertices written.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x188358
 */

/* LEVEL_01.REL:0x188358 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float life;
    float life_step;
    Vec3 position;
    Vec3 velocity;
    Vec3 target;
    float size;
    float distance;
} Spark;

typedef struct {
    char pad00[0x18];
    float advance;
    float pull;
    float keep;
    float length;
    unsigned int color;
} SparkConfig;

typedef struct {
    char pad00[0x18];
    Vec3 direction;
    Vec3 origin;
} Beam;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Spark *sparks;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    Block list;
    int pad10;
    Beam *beam;
    float reach;
    float strength;
    SparkConfig *config;
} Emitter;

typedef struct {
    float matrix[16];
    Vec3 right;
    float pad4C;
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

extern int rand(void);
extern float sqrtf(float x);
extern void func_121A28(Vec3 *out, Vec3 *axis, float cosine, float angle);

static __inline__ unsigned int PackUv(unsigned short u, unsigned short v)
{
    return u | (v << 16);
}

static __inline__ unsigned int PackColor(int r, int g, int b, int a)
{
    return (a << 24) | (b << 16) | (g << 8) | r;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Min(float a, float b)
{
    return (a + b - Abs(b - a)) * 0.5f;
}

static __inline__ float NextRandom(float seed)
{
    float quotient = (int)(seed * 7.826379260222893e-06f);

    return Abs((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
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

int func_186F10(Vertex *out, int capacity, Block *list, Setup *setup)
{
    Emitter *emitter = (Emitter *)list;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    SparkConfig *config = emitter->config;
    unsigned int uv_right = PackUv(setup->u, 0);
    unsigned int uv_bottom = PackUv(0, setup->v);
    unsigned int uv_corner = PackUv(setup->u, setup->v);
    float shade = emitter->strength * (config->color & 0xFF);
    float alpha = emitter->strength * ((config->color >> 24) & 0xFF);
    float reach = emitter->reach;
    float advance = config->advance;
    float pull = emitter->strength * config->pull;
    float keep = Lerp(1.0f, config->keep, ((Emitter *)list)->strength);
    float right_x = setup->view->right.x;
    float right_y = setup->view->right.y;
    float right_z = setup->view->right.z;
    float up_x = setup->view->up.x;
    float up_y = setup->view->up.y;
    float up_z = setup->view->up.z;
    float eye_x = setup->view->eye.x;
    float eye_y = setup->view->eye.y;
    float eye_z = setup->view->eye.z;
    float origin_x = emitter->beam->origin.x;
    float origin_y = emitter->beam->origin.y;
    float origin_z = emitter->beam->origin.z;
    float direction_x = emitter->beam->direction.x;
    float direction_y = emitter->beam->direction.y;
    float direction_z = emitter->beam->direction.z;
    float seed = rand();
    float center_x = setup->view->center.x;
    float center_y = setup->view->center.y;
    float center_z = setup->view->center.z;
    float width = setup->view->width;
    float height = setup->view->height;
    float scale_x = setup->view->scale_x;
    float scale_y = setup->view->scale_y;
    float m00 = setup->view->matrix[0];
    float m01 = setup->view->matrix[1];
    float m02 = setup->view->matrix[2];
    float m03 = setup->view->matrix[3];
    float m10 = setup->view->matrix[4];
    float m11 = setup->view->matrix[5];
    float m12 = setup->view->matrix[6];
    float m13 = setup->view->matrix[7];
    float m20 = setup->view->matrix[8];
    float m21 = setup->view->matrix[9];
    float m22 = setup->view->matrix[10];
    float m23 = setup->view->matrix[11];
    float m30 = setup->view->matrix[12];
    float m31 = setup->view->matrix[13];
    float m32 = setup->view->matrix[14];
    float m33 = setup->view->matrix[15];
    Block *block;

    for (block = list->next; block != list; block = block->next) {
        int room = limit - vertex;
        Spark *spark;
        Spark *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        spark = block->sparks + block->first;
        end = spark + block->count;
        do {
            float life = spark->life;
            Vec3 *position = &spark->position;
            float x, y, z;
            float vx, vy, vz;
            float distance;
            float size;
            float cross_x, cross_y, cross_z;
            float square;
            float eye_inverse;
            float side_x, side_y;
            float length;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (life < 0.0f) {
                *spark = *--end;
                continue;
            }
            spark->life = life - spark->life_step;
            distance = spark->distance;
            vx = spark->velocity.x;
            vy = spark->velocity.y;
            vz = spark->velocity.z;
            x = position->x;
            y = position->y;
            z = position->z;
            if (reach - distance < -2.0f) {
                distance = 1048576.0f;
            } else {
                float dx, dy, dz;
                float square;

                x += (origin_x + direction_x * distance - spark->target.x) * 0.7f;
                y += (origin_y + direction_y * distance - spark->target.y) * 0.7f;
                z += (origin_z + direction_z * distance - spark->target.z) * 0.7f;
                distance = Min(distance + advance, reach);
                spark->target.x = origin_x + direction_x * distance;
                spark->target.y = origin_y + direction_y * distance;
                spark->target.z = origin_z + direction_z * distance;
                dx = spark->target.x - x;
                dy = spark->target.y - y;
                dz = spark->target.z - z;
                square = dx * dx + dy * dy + dz * dz;
                if (square > 0.4f * 0.4f) {
                    float scale = pull * (1.0f / sqrtf(square));

                    vx = keep * (vx + dx * scale);
                    vy = keep * (vy + dy * scale);
                    vz = keep * (vz + dz * scale);
                } else {
                    Vec3 push;
                    float scale = seed * (3.1044087e-11f * STEP) + (2.0f / 25.0f);
                    float second = NextRandom(seed);
                    float cosine = second * 2.7939678e-10f + -0.3f;
                    float third = NextRandom(second);
                    float angle = third * 2.9258362e-09f - 3.1415927f;

                    seed = NextRandom(third);
                    func_121A28(&push, &emitter->beam->direction, cosine, angle);
                    vx += push.x * scale;
                    vy += push.y * scale;
                    vz += push.z * scale;
                }
                spark->velocity.x = vx;
                spark->velocity.y = vy;
                spark->velocity.z = vz;
            }
            spark->distance = distance;
            x += vx;
            y += vy;
            z += vz;
            {
                float rx = x - origin_x;
                float ry = y - origin_y;
                float rz = z - origin_z;
                float along = rx * direction_x + ry * direction_y + rz * direction_z;
                float square;

                rx -= along * direction_x;
                ry -= along * direction_y;
                rz -= along * direction_z;
                square = rx * rx + ry * ry + rz * rz;
                size = spark->size;
                if (square > 36.0f) {
                    *spark = *--end;
                    continue;
                }
                if (square > 9.0f)
                    size *= (36.0f - square) * 0.037037037f;
            }
            position->x = x;
            position->y = y;
            position->z = z;
            {
                float ex = x - eye_x;
                float ey = y - eye_y;
                float ez = z - eye_z;
                float eye_square;

                cross_x = ey * vz - ez * vy;
                cross_y = ez * vx - ex * vz;
                cross_z = ex * vy - ey * vx;
                square = cross_x * cross_x + cross_y * cross_y + cross_z * cross_z;
                if (square < 0.00048828125f)
                    goto next;
                eye_square = ex * ex + ey * ey + ez * ez;
                eye_inverse = 1.0f / sqrtf(eye_square);
            }
            {
                float across = sqrtf(square);
                float inverse_across = 1.0f / across;

                side_x = inverse_across * (cross_x * right_x + cross_y * right_y + cross_z * right_z);
                side_y = inverse_across * (cross_x * up_x + cross_y * up_y + cross_z * up_z);
                length = across * eye_inverse * config->length;
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float near_size, near_length;
                float size_x, size_y;
                float length_x, length_y;
                float edge_x, edge_y;
                float sx, sy, sz;
                float cx, cy;

                if (w < (length < size ? size : length))
                    goto next;
                inverse = 1.0f / w;
                sx = px * inverse;
                sy = py * inverse;
                sz = pz * inverse;
                near_size = size * inverse;
                near_length = length * inverse;
                size_x = side_x * (scale_x * near_size);
                size_y = side_y * (scale_y * near_size);
                length_x = side_y * (scale_x * near_length);
                length_y = side_x * (scale_y * near_length);
                cx = center_x + sx;
                cy = center_y + sy;
                edge_x = Abs(sx) - Abs(size_x) - Abs(length_x);
                edge_y = Abs(sy) - Abs(size_y) - Abs(length_y);
                x0 = cx - size_x - length_x;
                y0 = cy - size_y + length_y;
                x1 = cx - size_x + length_x;
                y1 = cy - size_y - length_y;
                x2 = cx + size_x - length_x;
                y2 = cy + size_y + length_y;
                x3 = cx + size_x + length_x;
                y3 = cy + size_y - length_y;
                depth = center_z + sz;
                if (width < edge_x || height < edge_y)
                    goto next;
            } while (0);
            {
                float fade = Min(life * 10.0f, 1.0f);
                int level = shade * fade;

                color = PackColor(level, level, level, alpha * fade);
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 36 bytes shorter */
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
            spark++;
        } while (spark != end);
        block->count = end - (block->sparks + block->first);
    }
    return vertex - out;
}
