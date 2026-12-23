/* RAC5 role
 * Symbol: func_108498
 * Name: DrawShimmerSprites
 * Kind: descriptive
 * Subsystem: Effects / Particle drawing
 * Confidence: high
 * Behavior: Steps and draws a list of 56-byte sprites whose picture is taken
 *   from their own place on the screen. A sprite whose life has reached 1 is
 *   removed. For the others it advances the life, scales the size, builds the
 *   side vector from the view direction and the axis of the sprite, places the
 *   centre (relative to a parent matrix when there is one) and projects the
 *   centre and five points around it. The six vertices use the screen position
 *   as texture coordinates, two of them moved by the offsets of the sprite,
 *   and are kept only when at least one lies inside 512 by 416. A point too
 *   close to the camera drops the sprite for this frame.
 * Evidence: The accepted LEVEL_07:0x1082A8 registers this function for
 *   56-byte records. The vertex, view and list records are the ones of the
 *   other particle draw callbacks, func_1FF5F0 turns the coordinates into
 *   unsigned numbers, and the limits 512 and 416 are the frame size. The
 *   return value is the number of vertices written.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x108498; one complete USA placement
 */

/* LEVEL_07.REL:0x108498 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float s;
    float t;
    float q;
    int pad0C;
    float r, g, b, a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
    float pad3C;
} Matrix;

typedef struct {
    char pad00[0x10];
    unsigned int color;
    char pad14[8];
    unsigned char center_alpha;
    unsigned char edge_alpha;
} ShimmerStyle;

typedef struct {
    float life;
    float life_step;
    float size;
    float growth;
    Vec3 position;
    Matrix *parent;
    Vec3 axis;
    ShimmerStyle *style;
    int offset_s;
    int offset_t;
} Shimmer;

typedef struct Block {
    struct Block *previous;
    struct Block *next;
    Shimmer *sprites;
    unsigned short first;
    unsigned short count;
} Block;

typedef struct {
    float matrix[16];
    char pad40[0x20];
    Vec3 forward;
    char pad6C[0x54];
    Vec3 center;
} View;

typedef struct {
    View *view;
} Setup;

extern float D_0021AD4C;

extern float sqrtf(float x);
extern unsigned int func_1FF5F0(float value) __attribute__((const));

static __inline__ void LimitHigh(float *value, const float *high)
{
    if (*value > *high)
        *value = *high;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ unsigned int PackCoord(unsigned int s, unsigned int t)
{
    return s | (t << 16);
}

#define PROJECT(px, py, pz)                                    \
    do {                                                       \
        float cx = (px) * m00 + (py) * m10 + (pz) * m20 + m30; \
        float cy = (px) * m01 + (py) * m11 + (pz) * m21 + m31; \
        float cz = (px) * m02 + (py) * m12 + (pz) * m22 + m32; \
        float w = (px) * m03 + (py) * m13 + (pz) * m23 + m33;  \
        float inverse;                                         \
                                                               \
        if (w < 0.001f)                                        \
            goto next;                                         \
        inverse = 1.0f / w;                                    \
        screen_x = (int)(center_x + cx * inverse);             \
        screen_y = (int)(center_y + cy * inverse);             \
        screen_z = (int)(center_z + cz * inverse);             \
    } while (0)

#define SET_VERTEX(vertex, coord, color)                \
    do {                                                \
        Vertex *dst = (vertex);                         \
                                                        \
        dst->s = (coord) & 0xFFFF;                      \
        dst->t = ((coord) >> 16) & 0xFFFF;              \
        dst->q = 1.0f;                                  \
        dst->r = ((color) & 0xFF) * 0.5f;               \
        dst->g = (((color) & 0xFF00) >> 8) * 0.5f;      \
        dst->b = (((color) & 0xFF0000) >> 16) * 0.5f;   \
        dst->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        dst->x = screen_x;                              \
        dst->y = screen_y;                              \
        dst->z = screen_z;                              \
        dst->w = 1.0f;                                  \
    } while (0)

#define WITH_ALPHA(color, alpha) (((color) & 0xFFFFFF) | ((alpha) << 24))

int func_108498(Vertex *out, int capacity, Block *list, Setup *setup)
{
    Vertex *vertex = out;
    Vertex *limit = out + capacity;
    float center_x = setup->view->center.x;
    float center_y = setup->view->center.y;
    float center_z = setup->view->center.z;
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
        Shimmer *first;
        Shimmer *end;
        Shimmer *sprite;

        if (room < block->count * 6) {
            block->count = room / 6;
            if (block->count == 0)
                continue;
        }
        first = block->sprites + block->first;
        end = first + block->count;
        sprite = first;
        do {
            Vec3 side;
            Vec3 center;
            Vec3 right;
            Vec3 up;
            ShimmerStyle *style;
            unsigned int edge_color;
            unsigned int coord;
            float x, y, z;
            float diagonal;
            float limit_life;
            float screen_x, screen_y, screen_z;
            Vertex *v;
            int outside;

            if (sprite->life == 1.0f) {
                if (sprite == first) {
                    first++;
                    sprite++;
                } else {
                    *sprite = *--end;
                }
                continue;
            }
            sprite->life += sprite->life_step;
            limit_life = 1.0f;
            LimitHigh(&sprite->life, &limit_life);
            style = sprite->style;
            sprite->size *= sprite->growth;
            Cross(&side, &setup->view->forward, &sprite->axis);
            Normalize(&side);
            if (sprite->parent != 0) {
                AddScaled(&center, &sprite->parent->position, &sprite->parent->right, sprite->position.x);
                AddScaled(&center, &center, &sprite->parent->up, sprite->position.y);
                AddScaled(&center, &center, &sprite->parent->forward, sprite->position.z);
            } else {
                Copy(&center, &sprite->position);
            }
            diagonal = 0.707f;
            Scale(&right, sprite->size, &side);
            Scale(&up, sprite->size, &sprite->axis);
            right.x *= D_0021AD4C;
            edge_color = WITH_ALPHA(style->color, style->edge_alpha);

            PROJECT(center.x, center.y, center.z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f + sprite->offset_s), func_1FF5F0(screen_y * 0.30769232f + sprite->offset_t));
            SET_VERTEX(vertex, coord, WITH_ALPHA(style->color, style->center_alpha));

            x = center.x + right.x * D_0021AD4C;
            y = center.y + right.y;
            z = center.z + right.z;
            PROJECT(x, y, z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f), func_1FF5F0(screen_y * 0.30769232f));
            SET_VERTEX(vertex + 1, coord, edge_color);

            x = center.x + (right.x + up.x) * diagonal;
            y = center.y + (right.y + up.y) * diagonal;
            z = center.z + (right.z + up.z) * diagonal;
            PROJECT(x, y, z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f + sprite->offset_s), func_1FF5F0(screen_y * 0.30769232f + sprite->offset_t));
            SET_VERTEX(vertex + 2, coord, edge_color);

            x = center.x + up.x;
            y = center.y + up.y;
            z = center.z + up.z;
            PROJECT(x, y, z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f), func_1FF5F0(screen_y * 0.30769232f));
            SET_VERTEX(vertex + 3, coord, edge_color);

            Negate(&right, &right);
            x = center.x + (right.x + up.x) * diagonal;
            y = center.y + (right.y + up.y) * diagonal;
            z = center.z + (right.z + up.z) * diagonal;
            PROJECT(x, y, z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f), func_1FF5F0(screen_y * 0.30769232f));
            SET_VERTEX(vertex + 4, coord, edge_color);

            x = center.x + right.x;
            y = center.y + right.y;
            z = center.z + right.z;
            PROJECT(x, y, z);
            coord = PackCoord(func_1FF5F0(screen_x * 0.25f), func_1FF5F0(screen_y * 0.30769232f));
            SET_VERTEX(vertex + 5, coord, edge_color);

            outside = 1;
            v = vertex;
            do {
                if (v->x >= 0.0f && v->x <= 512.0f && v->y >= 0.0f && v->y <= 416.0f)
                    outside = 0;
                v++;
            } while (v < vertex + 6);
            if (!outside)
                vertex += 6;
        next:
            sprite++;
        } while (sprite != end);
        block->count = end - first;
        block->first = first - block->sprites;
    }
    return vertex - out;
}
