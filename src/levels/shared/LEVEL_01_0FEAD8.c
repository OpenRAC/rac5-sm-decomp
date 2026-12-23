/* RAC5 role
 * Symbol: func_0FEAD8
 * Name: BuildFadingSprites
 * Kind: descriptive
 * Subsystem: Particles / Sprite vertices
 * Confidence: high
 * Behavior: Fills a vertex array with screen sprites, two corners for each
 *   particle of a list of blocks. The size follows the particle age, the age
 *   also gives the alpha, and particles that are too near or outside the clip
 *   limits are skipped. When the array is too small the block count is cut. It
 *   returns the number of vertices written.
 * Evidence: Same block list, view and vertex layout as the accepted sprite
 *   builder class (LEVEL_15:0x126280). The texture mask comes from the view
 *   size and the age is one minus the remaining life times its rate.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0FEAD8, LEVEL_02.REL + 0x104C88,
 *   LEVEL_03.REL + 0x0FD370 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0FEAD8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Shape {
    char pad00[8];
    float size;
    float growth;
} Shape;

typedef struct Particle {
    float life;
    float rate;
    Vec3 pos;
    char pad14[0xC];
    float size;
    unsigned int color;
    unsigned int texture;
    Shape *shape;
} Particle;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
} Block;

typedef struct Group {
    Block *last;
    Block *first;
} Group;

typedef struct Camera {
    float m[4][4];
    char pad40[0x80];
    Vec3 center;
    float clip_x;
    float clip_y;
    float scale_x;
    float scale_y;
} Camera;

typedef struct View {
    Camera *camera;
    unsigned short width;
    unsigned short height;
} View;

typedef struct Vertex {
    float s, t, q;
    int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern float fabsf(float x);

static inline void SetColor(Vertex *out, unsigned int color)
{
    out->r = (color & 0xFF) * 0.5f;
    out->g = ((color & 0xFF00) >> 8) * 0.5f;
    out->b = ((color & 0xFF0000) >> 16) * 0.5f;
    out->a = ((color & 0xFF000000) >> 24) * 0.5f;
}

int func_0FEAD8(Vertex *vertices, int max, Group *group, View *view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Camera *camera = view->camera;
    unsigned int width = view->width;
    unsigned int height = view->height;
    unsigned int mask = width | (width >> 1) | (height << 16) | (height << 15);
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
    Block *block;

    for (block = group->first; block != (Block *)group; block = block->next) {
        int room = end - out;
        Particle *p;
        Particle *last;

        if (room < block->count * 2) {
            block->count = room / 2;
            if (block->count == 0)
                continue;
        }
        p = &block->particles[block->start];
        last = p + block->count;
        do {
            float age = 1.0f - (p->life + 1.0f) * p->rate;
            float size = p->size * (p->shape->size + p->shape->growth * age);
            float px = p->pos.x;
            float py = p->pos.y;
            float pz = p->pos.z;
            int x0, y0, x1, y1, depth;
            unsigned int color;
            unsigned int uv0;
            unsigned int uv1;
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
                radius = size * inv;
                nx = x * inv;
                ny = y * inv;
                nz = z * inv;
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

            color = p->color | ((int)(age * 255.9f * age) << 24);
            uv0 = p->texture & mask;
            uv1 = (p->texture >> 2) & mask;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes longer */
                out[0].s = uv0 & 0xFFFF;
                out[0].t = (uv0 >> 16) & 0xFFFF;
                out[0].w = 1.0f;
                out[0].x = x0;
                out[0].y = y0;
                out[0].z = depth;
                SetColor(&out[0], color);
            } while (0);
            v = &out[1];
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 102 of 453 words differ */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 7 of 453 words differ */
                    v->s = uv1 & 0xFFFF;
                    v->t = (uv1 >> 16) & 0xFFFF;
                    v->q = 1.0f;
                } while (0);
                SetColor(v, color);
                v->x = x1;
                v->y = y1;
                v->z = depth;
                v->w = 1.0f;
            } while (0);
            out += 2;
        next:
            ;
        } while (++p != last);
        block->count = last - &block->particles[block->start];
    }
    return out - vertices;
}
