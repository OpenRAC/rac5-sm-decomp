/* RAC5 role
 * Symbol: func_0FFB60
 * Name: DrawBouncingParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Draw callback of a particle group. For every block of the group
 *   it first limits the particle count to the room left in the vertex buffer.
 *   Each particle gets its gravity and moves by its velocity. When it falls
 *   below its own floor height and has bounces left, it is mirrored above the
 *   floor and its velocity is reduced by the friction and bounce factors;
 *   without bounces left it is removed once it is completely below the floor.
 *   The others are projected with the view, rejected when they are too near or
 *   outside the limits, and written as sprites of two vertices, with the
 *   corners swapped by the mirror value. The block is updated and the number
 *   of vertices written is returned.
 * Evidence: LEVEL_01:0x100D88 passes the address of this function with a
 *   record size of 60 to LEVEL_01:0x096948, which fills the key of a particle
 *   group, and LEVEL_01:0x096B20 finds or creates the group. The record here
 *   has 60 bytes. The effect that spawns these particles is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FFB60, LEVEL_02.REL + 0x105D10,
 *   LEVEL_03.REL + 0x0FE3F8 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0FFB60 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vertex {
    float s, t, q;
    float pad_0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct View {
    float m[4][4];
    unsigned char pad_40[0x80];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct Context {
    View *view;
} Context;

typedef struct Particle {
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    float floor;
    float gravity;
    float bounce;
    float friction;
    unsigned int uv0;
    unsigned int uv1;
    unsigned short flip;
    unsigned short bounces;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *data;
    unsigned short first;
    unsigned short count;
} Block;

extern float fabsf(float x);

#define SET_TEXTURE(v, uv)                                       \
    (v)->s = (float)((uv) & 0xFFFF);                             \
    (v)->t = (float)(((uv) >> 16) & 0xFFFF)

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

#define SET_FIRST_VERTEX(vertex, uv, color, px, py, pz)          \
    do {                                                         \
        Vertex *v = (vertex);                                    \
                                                                 \
        SET_TEXTURE(v, uv);                                      \
        SET_POSITION(v, px, py, pz);                             \
        SET_COLOR(v, color);                                     \
    } while (0)

#define SET_LAST_VERTEX(vertex, uv, color, px, py, pz)           \
    {                                                            \
        Vertex *v = (vertex);                                    \
                                                                 \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 61 of 1162 words differ */ \
            SET_TEXTURE(v, uv);                                  \
            v->q = 1.0f;                                         \
        } while (0);                                             \
        SET_COLOR(v, color);                                     \
        SET_POSITION(v, px, py, pz);                             \
    }

int func_0FFB60(Vertex *vertices, int capacity, Block *group, Context *context)
{
    Vertex *end = vertices + capacity;
    View *view = context->view;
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
        Particle *first;
        Particle *last;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0)
                continue;
        }
        first = block->data + block->first;
        last = first + block->count;
        particle = first;
        do {
            float vx = particle->velocity.x;
            float vy = particle->velocity.y - particle->gravity;
            float vz = particle->velocity.z;
            float px = particle->position.x + vx;
            float py = particle->position.y + vy;
            float pz = particle->position.z + vz;
            float x, y, z, w;
            float size = particle->size;
            float floor = particle->floor;
            float inverse_w;
            float screen_size;
            float width, height;
            float screen_x, screen_y, screen_z;
            float extent_x, extent_y;
            int x0, y0, x1, y1, depth;
            unsigned int color, uv0, uv1;

            if (py < floor) {
                if (particle->bounces != 0) {
                    py = floor * 2.0f - py;
                    vx *= particle->friction;
                    vz *= particle->friction;
                    vy *= -particle->bounce;
                    particle->velocity.x = vx;
                    particle->velocity.z = vz;
                    particle->bounces--;
                } else if (py + size < floor) {
                    if (particle == first) {
                        first++;
                        particle++;
                        continue;
                    }
                    last--;
                    *particle = *last;
                    continue;
                }
            }
            particle->velocity.y = vy;
            particle->position.x = px;
            particle->position.y = py;
            particle->position.z = pz;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 174 of 1162 words differ */
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                z = px * m02 + py * m12 + pz * m22 + m32;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < size)
                    goto next;
                inverse_w = 1.0f / w;
                screen_size = size * inverse_w;
                screen_x = x * inverse_w;
                screen_y = y * inverse_w;
                screen_z = z * inverse_w;
                width = scale_x * screen_size;
                height = scale_y * screen_size;
                extent_x = fabsf(screen_x) - width;
                extent_y = fabsf(screen_y) - height;
                x0 = (int)(center_x + screen_x - width);
                y0 = (int)(center_y + screen_y - height);
                x1 = (int)(center_x + screen_x + width);
                y1 = (int)(center_y + screen_y + height);
                depth = (int)(center_z + screen_z);
                if (extent_x > limit_x || extent_y > limit_y)
                    goto next;
            } while (0);
            color = particle->color;
            uv0 = particle->uv0;
            uv1 = particle->uv1;
            if (particle->flip == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 62 of 1162 words differ */
                    SET_FIRST_VERTEX(out, uv0, color, (float)x0, (float)y0, (float)depth);
                    SET_LAST_VERTEX(out + 1, uv1, color, (float)x1, (float)y1, (float)depth);
                } while (0);
            } else if (particle->flip == 1) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 62 of 1162 words differ */
                    SET_FIRST_VERTEX(out, uv0, color, (float)x0, (float)y1, (float)depth);
                    SET_LAST_VERTEX(out + 1, uv1, color, (float)x1, (float)y0, (float)depth);
                } while (0);
            } else if (particle->flip == 2) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 62 of 1162 words differ */
                    SET_FIRST_VERTEX(out, uv0, color, (float)x1, (float)y1, (float)depth);
                    SET_LAST_VERTEX(out + 1, uv1, color, (float)x0, (float)y0, (float)depth);
                } while (0);
            } else {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 62 of 1162 words differ */
                    SET_FIRST_VERTEX(out, uv0, color, (float)x1, (float)y0, (float)depth);
                    SET_LAST_VERTEX(out + 1, uv1, color, (float)x0, (float)y1, (float)depth);
                } while (0);
            }
            out += 2;
        next:
            particle++;
        } while (particle != last);
        block->first = first - block->data;
        block->count = last - first;
    }
    return out - vertices;
}
