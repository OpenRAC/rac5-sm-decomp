/* RAC5 role
 * Symbol: func_119BA8
 * Name: UpdateAndTesselateFireSmoke
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Batch callback of a fire and smoke effect. It ages every
 *   particle by one frame, replaces a dead one by the last one of its block,
 *   moves the others with drag, lift and the scrolling speed of the battle,
 *   and projects them to the screen. Each particle that is not off the screen
 *   is written as two sprites of two vertices, the fire and the smoke, with
 *   sizes and opacity that follow its remaining life. The number of written
 *   vertices is returned.
 * Evidence: The record of 56 bytes is the one that the particle spawner of
 *   this module fills, and the scrolling speed is read at 0x44060 of
 *   D_002A8B58. The same function in OpenRAC/rac-sac-decomp is named
 *   GCS_FIRESMOKE_UpdateAndTesselate; there the two sprites are drawn through
 *   a library call instead of being written to the vertex buffer.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x119BA8, LEVEL_21.REL + 0x119BA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x119BA8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

/* The view of the frame: the projection matrix, then the screen center and the culling limits. */
typedef struct {
    float m[4][4];
    float view[4][4];
    char pad_80[0x40];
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
} DrawContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct Block {
    struct Block *previous;
    struct Block *next;
    void *data;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float lift;
    float drag;
    float fire_start;
    float fire_end;
    float smoke_start;
    float smoke_end;
    float fade_rate;
    float drift_gain;
    float drift;
} Motion;

typedef struct {
    float age;
    float rate;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int color;
    float light;
    float rest;
    unsigned int corners;
    Motion *motion;
} Particle;

typedef struct {
    float u;
    float v;
    float q;
    int pad_0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

/* The state of the battle; only its scrolling speed is used here. */
typedef struct {
    char pad_00[0x44060];
    Vec3 scroll;
} Battle;

extern Battle D_002A8B58;

extern float fabsf(float x);

static inline void SetVec3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline unsigned int PackMask(unsigned int width, unsigned int height)
{
    return width | (width >> 1) | (height << 16) | (height << 15);
}

static inline unsigned int PackGray(int shade, int alpha)
{
    unsigned int color = alpha << 24;

    color |= shade << 16;
    color |= shade << 8;
    color |= shade;
    return color;
}

static inline float Min(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->red = (float)(color & 0xFF) * 0.5f;
    vertex->green = (float)((color & 0xFF00) >> 8) * 0.5f;
    vertex->blue = (float)((color & 0xFF0000) >> 16) * 0.5f;
    vertex->alpha = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static inline void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static inline void SetCorner(Vertex *vertex, unsigned int corner)
{
    vertex->u = (float)(corner & 0xFFFF);
    vertex->v = (float)((corner >> 16) & 0xFFFF);
}

static inline void SetFirst(Vertex *vertex, int x, int y, int z, unsigned int corner, unsigned int color)
{
    SetCorner(vertex, corner);
    SetPosition(vertex, (float)x, (float)y, (float)z);
    SetColor(vertex, color);
}

static inline void SetSecond(Vertex *vertex, int x, int y, int z, unsigned int corner, unsigned int color)
{
    SetCorner(vertex, corner);
    vertex->q = 1.0f;
    SetColor(vertex, color);
    SetPosition(vertex, (float)x, (float)y, (float)z);
}

/* The second vertex completes the sprite. */
#define WRITE_LAST(vertex, x, y, z, corner, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 20 bytes shorter */ \
        SetSecond(vertex, x, y, z, corner, color); \
    } while (0)

#define WRITE_CARD(vertex, left, top, right, bottom, depth, corner0, corner1, color) \
    do { \
        SetFirst(vertex, left, top, depth, corner0, color); \
        WRITE_LAST(vertex + 1, right, bottom, depth, corner1, color); \
        vertex += 2; \
    } while (0)

int func_119BA8(Vertex *vertices, int count, Block *group, DrawContext *context)
{
    Vertex *vertex = vertices;
    float scroll_x = D_002A8B58.scroll.x;
    float scroll_y = D_002A8B58.scroll.y;
    float scroll_z = D_002A8B58.scroll.z;
    Vertex *end = vertices + count;
    View *view = context->view;
    unsigned int mask = PackMask(context->width, context->height);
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
    Block *block;

    for (block = group->next; block != group; block = block->next) {
        unsigned int space = end - vertex;
        Particle *last;
        Particle *p;

        if (space < block->count * 4) {
            block->count = space / 4;
            if (block->count == 0)
                continue;
        }
        p = (Particle *)block->data + block->first;
        last = p + block->count;
        do {
            float age = p->age + 1.0f;
            float life = 1.0f - age * p->rate;
            Motion *motion;
            float drift, velocity_x, velocity_y, velocity_z, x, y, z, fire_size, smoke_size;
            int fire_left, fire_top, fire_right, fire_bottom;
            int smoke_left, smoke_top, smoke_right, smoke_bottom;
            int depth;

            if (life < 0.0f) {
                *p = *--last;
                continue;
            }
            p->age = age;
            motion = p->motion;
            drift = motion->drift + motion->drift_gain * (1.0f - life);
            velocity_x = motion->drag * p->velocity.x;
            velocity_y = motion->drag * p->velocity.y + motion->lift;
            velocity_z = motion->drag * p->velocity.z;
            x = p->position.x + velocity_x + scroll_x * drift;
            y = p->position.y + velocity_y + scroll_y * drift;
            z = p->position.z + velocity_z + scroll_z * drift;
            SetVec3(&p->velocity, velocity_x, velocity_y, velocity_z);
            SetVec3(&p->position, x, y, z);
            fire_size = p->size * (motion->fire_end + (motion->fire_start - motion->fire_end) * life);
            smoke_size = p->size * (motion->smoke_end + (motion->smoke_start - motion->smoke_end) * life);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 20 bytes shorter */
                float screen_x = x * m00 + y * m10 + z * m20 + m30;
                float screen_y = x * m01 + y * m11 + z * m21 + m31;
                float screen_z = x * m02 + y * m12 + z * m22 + m32;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inverse, view_x, view_y, view_z, fire_extent, smoke_extent, fire_x, fire_y, smoke_x, smoke_y;
                float edge_x, edge_y, fire_edge_x, fire_edge_y, smoke_edge_x, smoke_edge_y, card_x, card_y, card_z;

                if (w < fire_size)
                    goto next;
                inverse = 1.0f / w;
                view_x = screen_x * inverse;
                view_y = screen_y * inverse;
                view_z = screen_z * inverse;
                fire_extent = fire_size * inverse;
                smoke_extent = smoke_size * inverse;
                fire_x = scale_x * fire_extent;
                fire_y = scale_y * fire_extent;
                smoke_x = scale_x * smoke_extent;
                smoke_y = scale_y * smoke_extent;
                card_x = center_x + view_x;
                edge_x = fabsf(view_x);
                fire_edge_x = edge_x - fire_x;
                card_y = center_y + view_y;
                edge_y = fabsf(view_y);
                fire_edge_y = edge_y - fire_y;
                smoke_edge_x = edge_x - smoke_x;
                smoke_edge_y = edge_y - smoke_y;
                card_z = center_z + view_z;
                fire_left = (int)(card_x - fire_x);
                fire_top = (int)(card_y - fire_y);
                fire_right = (int)(card_x + fire_x);
                fire_bottom = (int)(card_y + fire_y);
                smoke_left = (int)(card_x - smoke_x);
                smoke_top = (int)(card_y - smoke_y);
                smoke_right = (int)(card_x + smoke_x);
                smoke_bottom = (int)(card_y + smoke_y);
                depth = (int)card_z;
                if (limit_x < fire_edge_x || limit_y < fire_edge_y || limit_x < smoke_edge_x || limit_y < smoke_edge_y)
                    goto next;
            } while (0);
            {
                float fade = Min(1.0f, life * motion->fade_rate);
                float alpha = life * 255.9f * life;
                int shade = (int)(p->light + life * p->rest);
                unsigned int corners = p->corners;
                unsigned int corner0 = corners & mask;
                unsigned int corner1 = (corners >> 2) & mask;
                unsigned int corner2 = (corners >> 4) & mask;
                unsigned int corner3 = (corners >> 6) & mask;
                unsigned int fire_color = p->color | ((int)alpha << 24);
                unsigned int smoke_color = PackGray(shade, (int)((255.9f - alpha) * fade));

                WRITE_CARD(vertex, fire_left, fire_top, fire_right, fire_bottom, depth, corner0, corner1, fire_color);
                WRITE_CARD(vertex, smoke_left, smoke_top, smoke_right, smoke_bottom, depth, corner2, corner3, smoke_color);
            }
next:
            p++;
        } while (p != last);
        block->count = last - ((Particle *)block->data + block->first);
    }
    return vertex - vertices;
}
