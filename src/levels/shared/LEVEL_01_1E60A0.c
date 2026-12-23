/* RAC5 role
 * Symbol: func_1E60A0
 * Name: WriteTurnedSpriteVertices
 * Kind: descriptive
 * Subsystem: Graphics / Particle geometry
 * Confidence: high
 * Behavior: Steps every sprite particle of a ring of record blocks and
 *   writes six screen-space strip vertices for each one that is on the screen.
 *   A step lowers the remaining life, moves the point by the drift of its
 *   setting record and turns its flat axis by a fixed angle; a particle whose
 *   life is over is replaced by the last one of its block. The size and the
 *   fade follow the remaining life, and the return value is the number of
 *   vertices written.
 * Evidence: The particle and setting records are those filled by the emitter
 *   at 0x1E6DF0, and the neighbor at 0x1E6DB0 registers this function with a
 *   record size of 40. The first and last vertex of a strip repeat a corner
 *   with a zero color, and the block count is lowered when the output has no
 *   room. The meaning of the unread setting fields comes from the emitter
 *   only.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1E60A0, LEVEL_02.REL + 0x1FAD38,
 *   LEVEL_03.REL + 0x1FE730 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1E60A0 */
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
    float speed_min;
    float speed_max;
    float fade_start;
    float size_end;
    float size_start;
    unsigned int color;
    Vec3 drift;
    float turn_min;
    float turn_max;
    float life_range;
    float speed_range;
    float size_range;
    float fade_rate;
    unsigned int rgb;
    float alpha;
    float turn_range;
} SpriteConfig;

typedef struct {
    float age;
    Vec3 position;
    SpriteConfig *config;
    float rate;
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

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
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

int func_1E60A0(Vertex *out, int capacity, Block *list, Setup *setup)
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
            float fade;
            float axis_x, axis_y;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (age < 0.0f) {
                *sprite = *--end;
                continue;
            }
            sprite->age = age;
            x = sprite->position.x + config->drift.x;
            y = sprite->position.y + config->drift.y;
            z = sprite->position.z + config->drift.z;
            sprite->position.x = x;
            sprite->position.y = y;
            sprite->position.z = z;
            radius = config->size_start + config->size_range * age;
            fade = Min(config->fade_rate * age, 1.0f);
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
                color = config->rgb | ((int)(config->alpha * fade) << 24);
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 43 of 775 words differ */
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
