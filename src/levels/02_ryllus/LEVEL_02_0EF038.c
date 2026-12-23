/* RAC5 role
 * Symbol: func_0EF038
 * Name: DrawPulsingSprite
 * Kind: descriptive
 * Subsystem: Graphics / Sprites
 * Confidence: high
 * Behavior: Draw callback for one sprite whose size follows a sine wave. The
 *   point is moved half a width towards the camera and projected; when it is
 *   in front of the camera and inside the clip range, a piece of the vertex
 *   stream is reserved for two vertices, submitted, and filled with the
 *   corners of the square and its color.
 * Evidence: LEVEL_02:0x0EF780 queues this function with a record that holds
 *   the position, the phase, the width and pulse size, the draw state and the
 *   color. D_002258F8 and D_00225920 give the vertex size and alignment of a
 *   draw state, func_09F040 submits vertices and func_09FA20 returns the
 *   texture size. Which effect uses it is unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0EF038; one complete USA placement
 */

/* LEVEL_02.REL:0x0EF038 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[4][4];
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    unsigned char pad80[0x40];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vec3 position;
    float phase;
    char pad10[4];
    float width;
    float pulse;
    unsigned int state;
    unsigned int color;
} Sprite;

extern int D_002258F8[];
extern int D_00225920[];
extern unsigned int D_002B3B08[1];
extern int D_002B3B10[1];
extern int D_002B3B28[1];
extern int D_002B3B30[1];
extern int D_002B3B38[1];

extern float sinf(float x);
extern float sqrtf(float x);
extern int func_09F040(unsigned int vertices, int count, unsigned int state, int d, int e, void *extra, unsigned int view);
extern void func_09FA20(int *width, int *height, int texture);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (squared < 2.384185791015625e-7f)
        return;
    scale = length / Sqrt(squared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Row(float x, float y, float z, float w, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + w * d;
}

static __inline__ void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static __inline__ Vertex *Reserve(int count, unsigned int state)
{
    unsigned int kind = (state & 0x3C) >> 2;
    unsigned int mask = D_00225920[kind] - 1;
    unsigned int start = (D_002B3B08[0] + mask) & ~mask;
    int room = D_002B3B10[0] - (start - D_002B3B08[0]);
    int bytes = count * D_002258F8[kind];

    if (room < bytes)
        return 0;
    D_002B3B28[0] = 0;
    D_002B3B30[0] = 0;
    D_002B3B38[0] = -1;
    D_002B3B10[0] = room - bytes;
    D_002B3B08[0] = start + bytes;
    if (func_09F040(start, count, state, 0, 0, 0, 0))
        return (Vertex *)start;
    return 0;
}

void func_0EF038(Camera *camera, Sprite *sprite)
{
    Vec3 step;
    Vec3 point;
    float size;
    float x0, y0, z0;
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    int left, top, right, bottom, depth;
    int width;
    int height;
    unsigned int texture;
    unsigned int color;
    Vertex *vertex;

    Subtract(&step, (const Vec3 *)&camera->position, &sprite->position);
    SetLength(&step, sprite->width * 0.5f);
    Add(&point, &sprite->position, &step);
    x0 = point.x;
    y0 = point.y;
    z0 = point.z;
    size = sprite->width + sprite->pulse * sinf(sprite->phase);
    offsetX = camera->offsetX;
    offsetY = camera->offsetY;
    offsetZ = camera->offsetZ;
    clipX = camera->clipX;
    clipY = camera->clipY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m02 = camera->m[0][2];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m12 = camera->m[1][2];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m22 = camera->m[2][2];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m32 = camera->m[3][2];
    m33 = camera->m[3][3];
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 32 bytes shorter */
        float x = Row(x0, y0, z0, 1.0f, m00, m10, m20, m30);
        float y = Row(x0, y0, z0, 1.0f, m01, m11, m21, m31);
        float z = Row(x0, y0, z0, 1.0f, m02, m12, m22, m32);
        float w = Row(x0, y0, z0, 1.0f, m03, m13, m23, m33);
        float inverse, scale, screen_x, screen_y, screen_z, half_width, half_height, over_x, over_y;

        if (w < size)
            return;
        inverse = 1.0f / w;
        screen_x = x * inverse;
        screen_y = y * inverse;
        screen_z = z * inverse;
        scale = size * inverse;
        half_width = scaleX * scale;
        half_height = scaleY * scale;
        left = offsetX + screen_x - half_width;
        top = offsetY + screen_y - half_height;
        right = offsetX + screen_x + half_width;
        bottom = offsetY + screen_y + half_height;
        depth = offsetZ + screen_z;
        over_x = __builtin_fabsf(screen_x) - half_width;
        over_y = __builtin_fabsf(screen_y) - half_height;
        if (over_x > clipX || over_y > clipY)
            return;
    } while (0);
    vertex = Reserve(2, sprite->state);
    if (vertex == 0)
        return;
    color = sprite->color;
    func_09FA20(&width, &height, (sprite->state >> 16) & 0x7FF);
    texture = width | (height << 16);
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 27 of 465 words differ */
        vertex->u = 0.0f;
        vertex->v = 0.0f;
        SetPosition(vertex, (float)left, (float)top, (float)depth);
        vertex->r = (float)(color & 0xFF) * 0.5f;
        vertex->g = (float)((color & 0xFF00) >> 8) * 0.5f;
        vertex->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
        vertex->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            Vertex *second = vertex + 1;

            second->u = texture & 0xFFFF;
            second->v = (texture >> 16) & 0xFFFF;
            second->q = 1.0f;
            second->r = (float)(color & 0xFF) * 0.5f;
            second->g = (float)((color & 0xFF00) >> 8) * 0.5f;
            second->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
            second->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
            SetPosition(second, (float)right, (float)bottom, (float)depth);
        } while (0);
    } while (0);
}
