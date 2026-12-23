/* RAC5 role
 * Symbol: func_0D24F0
 * Name: TessellateSpinningSprites
 * Kind: descriptive
 * Subsystem: Particles / Vertex output
 * Confidence: high
 * Behavior: Writes six screen-space strip vertices for every visible
 *   particle of a group and returns the number of vertices written. A particle
 *   whose delay is still positive is skipped, the alpha of a particle near the
 *   end of its life is lowered by its fade step, its position is projected
 *   with the matrix of the view, and a sprite in front of the near distance or
 *   outside the screen limits is left out. The quad is turned by the stored
 *   axis pair and its depth gets the particle's own offset. When the output
 *   has no room for a block, the count of the block is cut to what fits.
 * Evidence: The accepted registration function at 0x109DB8 passes this
 *   address with a particle size of 80 bytes, and the emitter at 0x10A370
 *   fills the same 80-byte record (position, size, life, fade step, axis pair,
 *   colour, delay). The vertex layout is the one of the accepted
 *   LEVEL_01:0x105050. SparkSprite_UpdateAndTesselate in
 *   OpenRAC/rac-sac-decomp has the same parameter list. func_13FF70 converts
 *   the alpha to unsigned; the meaning of the unused fields is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0D24F0, LEVEL_21.REL + 0x0D24F0; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0D24F0 */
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
    float size;
    float w_1C;
    float life;
    float fade;
    float fade_step;
    float axis_x;
    float axis_y;
    float turn_sin;
    float turn_cos;
    float growth;
    unsigned int color;
    float w_44;
    float delay;
    int depth_offset;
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
extern unsigned int func_13FF70(float value);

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

int func_0D24F0(Vertex *out, int capacity, Block *group, Setup *setup)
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
            float x, y, z, radius, axis_x, axis_y;
            unsigned int color;

            if (p->delay > 0.0f)
                goto next;
            if (p->life < p->fade) {
                float alpha = (float)(p->color >> 24) - p->fade_step;

                if (alpha < 0.0f)
                    alpha = 0.0f;
                p->color = (func_13FF70(alpha) << 24) | (p->color & 0xFFFFFF);
            }
            x = p->pos.x;
            y = p->pos.y;
            z = p->pos.z;
            radius = p->size;
            color = p->color;
            axis_x = p->axis_x;
            axis_y = p->axis_y;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                float px = x * m00 + y * m10 + z * m20 + m30;
                float py = x * m01 + y * m11 + z * m21 + m31;
                float pz = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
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
                right_x = axis_x * size_x;
                up_x = axis_y * size_x;
                right_y = axis_y * size_y;
                up_y = axis_x * size_y;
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
            depth += p->depth_offset;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 25 of 768 words differ */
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
