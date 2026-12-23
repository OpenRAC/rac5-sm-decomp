/* RAC5 role
 * Symbol: func_1F8B68
 * Name: UpdateFallingSprites
 * Kind: descriptive
 * Subsystem: Particles / Sprite vertices
 * Confidence: high
 * Behavior: Runs one frame of a list of particle blocks and draws it. Each
 *   particle loses its step from its life, is replaced by the last one of the
 *   block when the life ends, and otherwise falls by the gravity of its
 *   settings and moves by its velocity. A visible particle gives two vertices
 *   of a screen sprite whose size follows the life and whose color fades near
 *   the end. It returns the number of vertices written.
 * Evidence: Same block list, view and vertex layout as LEVEL_01:0x0FEAD8 and
 *   the accepted sprite builder class. Life, step, velocity, gravity at 0x24
 *   of the settings and the four float color values at 0x34 are read as such;
 *   the fade is the smaller of one and life times the fade rate.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1F8B68, LEVEL_19.REL + 0x195E38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_07.REL:0x1F8B68 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Settings {
    char pad00[0x14];
    float size;
    char pad18[0xC];
    float gravity;
    char pad28[8];
    float fade;
    float r, g, b, a;
} Settings;

typedef struct Particle {
    float life;
    Vec3 pos;
    Settings *settings;
    float step;
    Vec3 velocity;
    float size;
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

int func_1F8B68(Vertex *vertices, int max, Group *group, View *view)
{
    Vertex *out = vertices;
    Vertex *end = vertices + max;
    Camera *camera = view->camera;
    unsigned int corner = view->width | (view->height << 16);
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
            float life = p->life - p->step;
            Settings *settings = p->settings;

            if (life < 0.0f) {
                *p = *--last;
            } else {
                float t, size, alpha, px, py, pz;
                int x0, y0, x1, y1, depth;
                unsigned int color;
                Vertex *v;

                p->life = life;
                p->velocity.y += settings->gravity;
                p->pos.x += p->velocity.x;
                p->pos.y += p->velocity.y;
                p->pos.z += p->velocity.z;
                t = settings->fade * life;
                size = life * settings->size;
                size *= p->size;
                alpha = (t + 1.0f - fabsf(1.0f - t)) * 0.5f;
                px = p->pos.x;
                py = p->pos.y;
                pz = p->pos.z;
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

                color = ((int)(settings->a * alpha) << 24) | ((int)(settings->b * alpha) << 16) |
                        ((int)(settings->g * alpha) << 8) | (int)(settings->r * alpha);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes shorter */
                    out[0].s = 0.0f;
                    out[0].t = 0.0f;
                    out[0].w = 1.0f;
                    out[0].x = x0;
                    out[0].y = y0;
                    out[0].z = depth;
                    SetColor(&out[0], color);
                } while (0);
                v = &out[1];
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 476 words differ */
                    do {
                        v->s = corner & 0xFFFF;
                        v->t = (corner >> 16) & 0xFFFF;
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
                p++;
            }
        } while (p != last);
        block->count = last - &block->particles[block->start];
    }
    return out - vertices;
}
