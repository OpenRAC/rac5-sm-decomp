/* RAC5 role
 * Symbol: func_11B278
 * Name: DrawSparkSprites
 * Kind: descriptive
 * Subsystem: Particles / Draw
 * Confidence: high
 * Behavior: Draw callback of a particle stream. For every live particle it
 *   lowers the life, applies drag, gravity and wind to the velocity and the
 *   position, and projects the position to the screen. It writes one sprite
 *   for the bright core to the vertex buffer of the stream, and one sprite for
 *   the grey halo to the end of the draw buffer, going backward. Particles
 *   that are too near or off the screen are moved but not drawn, dead ones are
 *   replaced by the last one of the list, and a list is cut to the room that
 *   is left. At the end it submits the halo sprites with the next layer and a
 *   fixed blend mode. Returns the number of core vertices written.
 * Evidence: LEVEL_15:0x11C0D0 passes this function to LEVEL_15:0x07A808 with
 *   a record size of 0x38, the size of the particle used here, and func_07B840
 *   returns the texture key of the stream. func_07C908 submits the vertices
 *   that D_001B4648 and D_001B4650 describe. The four corner fields of a
 *   particle are texture coordinates packed two to a word. The names core and
 *   halo are inferred from the sizes and colours.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11B278, LEVEL_21.REL + 0x11B278; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11B278 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float gravity;
    float drag;
    float core_start;
    float core_end;
    float halo_start;
    float halo_end;
    float fade;
    float wind_gain;
    float wind;
} ParticleType;

typedef struct {
    float life;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    float light;
    float rest;
    unsigned int corners;
    ParticleType *type;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
    unsigned short stream;
} ParticleList;

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float m[16];
    char pad40[0x80];
    float center_x;
    float center_y;
    float center_z;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} Camera;

typedef struct {
    Camera *camera;
    unsigned short width;
    unsigned short height;
} View;

typedef struct {
    char pad00000[0x44060];
    Vec3 wind;
} Level;

extern int D_0014B0F4;
extern int D_001650F8[];
extern int D_001B4648[];
extern int D_001B4650[];
extern int D_001B4668[];
extern int D_001B4670[];
extern int D_001B4678[];
extern Level D_002A8B58;

extern float fabsf(float x);
extern int func_07B840(int stream);
extern int func_07C908(int start, int count, int key, int state, int e, int f, unsigned int view);

static inline void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float Lerp(float a, float b, float t)
{
    return b + (a - b) * t;
}

static inline float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static inline void SetColor(Vertex *v, unsigned int color)
{
    v->red = (float)(color & 0xFF) * 0.5f;
    v->green = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->blue = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->alpha = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void SetFirstCorner(Vertex *v, unsigned int texture, int x, int y, int z, unsigned int color)
{
    v->u = (float)(texture & 0xFFFF);
    v->v = (float)((texture >> 16) & 0xFFFF);
    v->x = (float)x;
    v->y = (float)y;
    v->z = (float)z;
    v->w = 1.0f;
    SetColor(v, color);
}

static inline void SetLastCorner(Vertex *v, unsigned int texture, int x, int y, int z, unsigned int color)
{
    v->u = (float)(texture & 0xFFFF);
    v->v = (float)((texture >> 16) & 0xFFFF);
    v->q = 1.0f;
    SetColor(v, color);
    v->x = (float)x;
    v->y = (float)y;
    v->z = (float)z;
    v->w = 1.0f;
}

/* A sprite is two vertices: the first corner, then the opposite one with q set. */
#define FIRST_CORNER(v, texture, x, y, z, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 446 of 918 words differ */ \
        SetFirstCorner(v, texture, x, y, z, color); \
    } while (0)

#define LAST_CORNER(v, texture, x, y, z, color) \
    do { \
        v++; \
        do { /* FAKEMATCH: the do { } while (0) group inside this macro only steers the compiler; without it 78 of 918 words differ */ \
            SetLastCorner(v, texture, x, y, z, color); \
        } while (0); \
    } while (0)

static inline unsigned int RaiseLayer(unsigned int key)
{
    return (((key & 0xFFFFFC3F) | 0xC0) & 0x7FFFFFF) | (((key >> 27) + 1) << 27);
}

static inline void ResetState(unsigned int view)
{
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
}

static inline void DrawLast(int count, int used, int key)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int active = D_0014B0F4 & (1 << i);

        if (active) {
            int end = D_001B4648[i] + D_001B4650[i];
            int size;

            ResetState(i);
            size = used * D_001650F8[(key >> 2) & 15];
            D_001B4650[i] -= size;
            func_07C908(end - size, count, key, 0, 0, 0, i);
        }
    }
}

static inline void Flush(int count, ParticleList *head)
{
    int used = count;

    if (count)
        DrawLast(count, used, RaiseLayer(func_07B840(head->stream)));
}

int func_11B278(Vertex *vertices, int capacity, ParticleList *head, View *view)
{
    Vertex *vertex = vertices;
    Vertex *limit = vertices + capacity;
    Vertex *halo = (Vertex *)(D_001B4648[0] + D_001B4650[0]);
    float wind_x = D_002A8B58.wind.x;
    float wind_y = D_002A8B58.wind.y;
    float wind_z = D_002A8B58.wind.z;
    unsigned int mask = view->width | (view->width >> 1) | (view->height << 16) | (view->height << 15);
    Camera *camera = view->camera;
    float center_x = camera->center_x;
    float center_y = camera->center_y;
    float center_z = camera->center_z;
    float limit_x = camera->limit_x;
    float limit_y = camera->limit_y;
    float scale_x = camera->scale_x;
    float scale_y = camera->scale_y;
    float m00 = camera->m[0];
    float m01 = camera->m[1];
    float m02 = camera->m[2];
    float m03 = camera->m[3];
    float m10 = camera->m[4];
    float m11 = camera->m[5];
    float m12 = camera->m[6];
    float m13 = camera->m[7];
    float m20 = camera->m[8];
    float m21 = camera->m[9];
    float m22 = camera->m[10];
    float m23 = camera->m[11];
    float m30 = camera->m[12];
    float m31 = camera->m[13];
    float m32 = camera->m[14];
    float m33 = camera->m[15];
    ParticleList *list;

    for (list = head->next; list != head; list = list->next) {
        unsigned int room = limit - vertex;
        Particle *particle;
        Particle *end;

        if (room < list->count * 4) {
            list->count = room / 4;
            if (list->count == 0)
                continue;
        }
        particle = list->particles + list->first;
        end = particle + list->count;
        do {
            float life = particle->life - particle->rate;

            if (life < 0.0f) {
                *particle = *--end;
            } else {
                ParticleType *type = particle->type;
                float vx;
                float vy;
                float vz;
                float px;
                float py;
                float pz;
                float wind;
                float core;
                float halo_size;
                float x;
                float y;
                float z;
                float w;
                Vertex *v;
                float inverse, core_x, core_y, halo_x, halo_y, sx, sy, sz, cx, cy, cz;
                float core_dx, core_dy, halo_dx, halo_dy;
                int core_left, core_top, core_right, core_bottom, halo_left, halo_top, halo_right, halo_bottom, depth;
                unsigned int corners, corner0, corner1, corner2, corner3;
                float glow;
                float fade;
                int gray;
                unsigned int core_color;
                int alpha;
                unsigned int halo_color;

                particle->life = life;
                wind = type->wind + type->wind_gain * (1.0f - life);
                vx = type->drag * particle->velocity.x;
                vy = type->drag * particle->velocity.y + type->gravity;
                vz = type->drag * particle->velocity.z;
                px = particle->position.x + vx + wind_x * wind;
                py = particle->position.y + vy + wind_y * wind;
                pz = particle->position.z + vz + wind_z * wind;
                Set(&particle->velocity, vx, vy, vz);
                Set(&particle->position, px, py, pz);
                core = particle->size * Lerp(type->core_start, type->core_end, life);
                halo_size = particle->size * Lerp(type->halo_start, type->halo_end, life);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    x = px * m00 + py * m10 + pz * m20 + m30;
                    y = px * m01 + py * m11 + pz * m21 + m31;
                    z = px * m02 + py * m12 + pz * m22 + m32;
                    w = px * m03 + py * m13 + pz * m23 + m33;
                    if (w < core)
                        goto next;
                    inverse = 1.0f / w;
                    sx = x * inverse;
                    core_x = scale_x * (core * inverse);
                    core_y = scale_y * (core * inverse);
                    halo_x = scale_x * (halo_size * inverse);
                    halo_y = scale_y * (halo_size * inverse);
                    sy = y * inverse;
                    sz = z * inverse;
                    cx = center_x + sx;
                    cy = center_y + sy;
                    cz = center_z + sz;
                    core_dx = fabsf(sx) - core_x;
                    core_dy = fabsf(sy) - core_y;
                    halo_dx = fabsf(sx) - halo_x;
                    halo_dy = fabsf(sy) - halo_y;
                    core_left = (int)(cx - core_x);
                    core_top = (int)(cy - core_y);
                    core_right = (int)(cx + core_x);
                    core_bottom = (int)(cy + core_y);
                    halo_left = (int)(cx - halo_x);
                    halo_top = (int)(cy - halo_y);
                    halo_right = (int)(cx + halo_x);
                    halo_bottom = (int)(cy + halo_y);
                    depth = (int)cz;
                    if (limit_x < core_dx || limit_y < core_dy || limit_x < halo_dx || limit_y < halo_dy)
                        goto next;
                } while (0);
                corners = particle->corners;
                corner0 = corners & mask;
                corner1 = (corners >> 2) & mask;
                corner2 = (corners >> 4) & mask;
                corner3 = (corners >> 6) & mask;
                fade = Min(life * type->fade, 1.0f);
                glow = life * 255.9f * life;
                gray = (int)(particle->light + life * particle->rest);
                core_color = particle->color | ((int)glow << 24);
                alpha = (int)((255.9f - glow) * fade);
                halo_color = (alpha << 24) | (gray << 16) | (gray << 8) | gray;
                v = vertex;
                FIRST_CORNER(v, corner0, core_left, core_top, depth, core_color);
                LAST_CORNER(v, corner1, core_right, core_bottom, depth, core_color);
                vertex += 2;
                v = halo - 2;
                halo = v;
                FIRST_CORNER(v, corner2, halo_left, halo_top, depth, halo_color);
                LAST_CORNER(v, corner3, halo_right, halo_bottom, depth, halo_color);
next:
                particle++;
            }
        } while (particle != end);
        list->count = end - (list->particles + list->first);
    }

    Flush(vertex - vertices, head);
    return vertex - vertices;
}
