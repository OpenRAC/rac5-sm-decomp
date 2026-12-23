/* RAC5 role
 * Symbol: func_1F60C0
 * Name: WriteSpinningSpriteVertices
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a particle effect. It lowers the remaining
 *   life of every particle in a list of record blocks and replaces a particle
 *   whose life is over by the last one of its block. The others move by their
 *   own velocity and turn their flat axis by their own spin; their size and
 *   alpha follow the remaining life. Each one is projected with the matrix of
 *   the view, skipped when it is nearer than its size or outside the screen
 *   limits, and written as six strip vertices. Returns the number of vertices
 *   written.
 * Evidence: The record of 0x34 bytes is the one that the emitter of the same
 *   effect in this module fills with a position, a velocity and the cosine and
 *   sine of an angle and of a spin. The arguments are those of the update
 *   callback in PAR_UpdateAndTesselate: vertex memory, capacity, group and
 *   context. The settings field at 0x10 is named growth from its use only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1F60C0; one complete USA placement
 */

/* LEVEL_07.REL:0x1F60C0 */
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
    float life_min;
    float life_max;
    float size_min;
    float size_max;
    float growth;
    unsigned int color;
    float spin_min;
    float spin_max;
    float life_scale;
    float size_scale;
    char pad28[8];
    unsigned int rgb;
    float alpha;
    float unknown38;
    float spin_scale;
} SpriteConfig;

typedef struct {
    float age;
    Vec3 position;
    SpriteConfig *config;
    float rate;
    Vec3 velocity;
    float axis_x;
    float axis_y;
    float turn_cosine;
    float turn_sine;
} Sprite;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Sprite *sprites;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    char pad40[0x80];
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

int func_1F60C0(Vertex *out, int capacity, Block *list, Setup *setup)
{
    View *view = setup->view;
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    unsigned int uv_right = PackUv(setup->u, 0);
    unsigned int uv_bottom = PackUv(0, setup->v);
    unsigned int uv_corner = PackUv(setup->u, setup->v);
    float center_x = view->center.x;
    float center_y = view->center.y;
    float center_z = view->center.z;
    float width = view->width;
    float height = view->height;
    float scale_x = view->scale_x;
    float scale_y = view->scale_y;
    float m00 = view->matrix[0];
    float m01 = view->matrix[1];
    float m02 = view->matrix[2];
    float m03 = view->matrix[3];
    float m10 = view->matrix[4];
    float m11 = view->matrix[5];
    float m12 = view->matrix[6];
    float m13 = view->matrix[7];
    float m20 = view->matrix[8];
    float m21 = view->matrix[9];
    float m22 = view->matrix[10];
    float m23 = view->matrix[11];
    float m30 = view->matrix[12];
    float m31 = view->matrix[13];
    float m32 = view->matrix[14];
    float m33 = view->matrix[15];
    Block *block;

    for (block = list->next; block != list; block = block->next) {
        int room = limit - vertex;
        Sprite *sprite;
        Sprite *end;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        sprite = block->sprites + block->first;
        end = sprite + block->count;
        do {
            float age = sprite->age - sprite->rate;
            SpriteConfig *config = sprite->config;
            float x, y, z;
            float radius;
            float axis_x, axis_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (age < 0.0f) {
                *sprite = *--end;
                continue;
            }
            sprite->age = age;
            x = sprite->position.x + sprite->velocity.x;
            y = sprite->position.y + sprite->velocity.y;
            z = sprite->position.z + sprite->velocity.z;
            sprite->position.x = x;
            sprite->position.y = y;
            sprite->position.z = z;
            radius = age * config->growth;
            {
                float ax = sprite->axis_x;
                float ay = sprite->axis_y;
                float s = sprite->turn_sine;
                float c = sprite->turn_cosine;

                axis_x = c * ax - s * ay;
                axis_y = c * ay + s * ax;
                sprite->axis_x = axis_x;
                sprite->axis_y = axis_y;
            }
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse;
                float size_x, size_y;
                float right_x, right_y;
                float up_x, up_y;
                float edge_x, edge_y;
                float size;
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
                right_x = axis_x * size_x;
                up_x = axis_y * size_x;
                right_y = axis_y * size_y;
                up_y = axis_x * size_y;
                edge_x = fabsf(sx) - fabsf(right_x) - fabsf(up_x);
                edge_y = fabsf(sy) - fabsf(right_y) - fabsf(up_y);
                x0 = center_x + sx - right_x - up_x;
                y0 = center_y + sy - right_y + up_y;
                x1 = center_x + sx - right_x + up_x;
                y1 = center_y + sy - right_y - up_y;
                x2 = center_x + sx + right_x - up_x;
                y2 = center_y + sy + right_y + up_y;
                x3 = center_x + sx + right_x + up_x;
                y3 = center_y + sy + right_y - up_y;
                depth = center_z + sz;
                if (width < edge_x || height < edge_y)
                    goto next;
            } while (0);
            color = config->rgb | ((int)(config->alpha * age) << 24);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 88 of 769 words differ */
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
            sprite++;
        } while (sprite != end);
        block->count = end - (block->sprites + block->first);
    }
    return vertex - out;
}
