/* RAC5 role
 * Symbol: func_07E6F8
 * Name: DrawUprightSprite
 * Kind: descriptive
 * Subsystem: Rendering / Immediate geometry
 * Confidence: high
 * Behavior: Draws a textured rectangle that always faces the screen and
 *   stays upright at a point of the world. It projects the point with the
 *   matrix of the view, returns when the point is nearer than the larger side
 *   or when the rectangle lies outside the view, sets the primitive bits of
 *   the draw state to a sprite, reserves two vertices in the pool of the view,
 *   limits the depth plus a bias to 24 bits and writes the upper left and the
 *   lower right corner with the color and the size of the texture.
 * Evidence: Same code as LEVEL_01 0x09B4A8 without the two axis values:
 *   matrix, screen origin, clip limits and scale of the view, the pool words
 *   D_001B4648 to D_001B4678 and the texture size from func_07D2E8. Only two
 *   corners are written and the state gets primitive kind 1 in bits 2 to 5.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x07E6F8, LEVEL_21.REL + 0x07E6F8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x07E6F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    Matrix projection;
    char pad40[0x80];
    Vec3 origin;
    float clipX;
    float clipY;
    float scaleX;
    float scaleY;
    char padDC[4];
    unsigned int index;
} View;

typedef struct {
    float s;
    float t;
    float q;
    float pad0C;
    float color[4];
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern int D_001650F8[];
extern int D_00165120[];
extern int D_001B4648[];
extern int D_001B4650[];
extern int D_001B4668[];
extern int D_001B4670[];
extern int D_001B4678[];

extern int func_07C908(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern void func_07D2E8(int *width, int *height, int texture);

static __inline__ Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_001B4648[view];
    int mask = D_00165120[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_001B4650[view] - (start - cursor);
    int size = D_001650F8[(state >> 2) & 0xF] * count;
    int end;

    if (left < size)
        return 0;
    end = start + size;
    left -= size;
    D_001B4668[view] = 0;
    D_001B4670[view] = 0;
    D_001B4678[view] = -1;
    D_001B4650[view] = left;
    D_001B4648[view] = end;
    if (!func_07C908(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ int Limit(int value, int high)
{
    int result = high;

    if (value < high)
        result = value;
    return result;
}

static __inline__ void SetPosition(Vertex *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->color[0] = (float)(color & 0xFF) * 0.5f;
    v->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->color[3] = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

static __inline__ unsigned int GetTextureSize(int texture)
{
    int width;
    int height;

    func_07D2E8(&width, &height, texture);
    return width | (height << 16);
}

/* Fills the vertex of the lower right corner, which carries the size of the texture. */
#define SET_LAST_VERTEX(at, px, py, pz, extent, rgba) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        Vertex *last = (at);                          \
                                                      \
        last->s = (extent) & 0xFFFF;                  \
        last->t = ((extent) >> 16) & 0xFFFF;          \
        last->q = 1.0f;                               \
        SetColor(last, rgba);                         \
        SetPosition(last, px, py, pz);                \
    } while (0)

#define SET_SPRITE(v, ax, ay, bx, by, depth, extent, rgba)     \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 130 of 446 words differ */ \
        (v)->s = 0;                                            \
        (v)->t = 0;                                            \
        SetPosition(v, ax, ay, depth);                         \
        SetColor(v, rgba);                                     \
        SET_LAST_VERTEX((v) + 1, bx, by, depth, extent, rgba); \
    } while (0)

static __inline__ float Larger(float a, float b)
{
    return a > b ? a : b;
}

void func_07E6F8(View *view, const Vec3 *point, unsigned int state, float width, float height, unsigned int color, int bias)
{
    float px = point->x;
    float py = point->y;
    float pz = point->z;
    float xx = view->projection.right.x;
    float xy = view->projection.right.y;
    float xz = view->projection.right.z;
    float xw = view->projection.right.w;
    float yx = view->projection.up.x;
    float yy = view->projection.up.y;
    float yz = view->projection.up.z;
    float yw = view->projection.up.w;
    float zx = view->projection.forward.x;
    float zy = view->projection.forward.y;
    float zz = view->projection.forward.z;
    float zw = view->projection.forward.w;
    float tx = view->projection.position.x;
    float ty = view->projection.position.y;
    float tz = view->projection.position.z;
    float tw = view->projection.position.w;
    float originX = view->origin.x;
    float originY = view->origin.y;
    float originZ = view->origin.z;
    float clipX = view->clipX;
    float clipY = view->clipY;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float x;
    float y;
    float z;
    float w;
    float limit;
    float inverse;
    float screenX;
    float screenY;
    float screenZ;
    float centerX;
    float centerY;
    float centerZ;
    float halfX;
    float halfY;
    float outsideX;
    float outsideY;
    float minX;
    float minY;
    float maxX;
    float maxY;
    int left;
    int top;
    int right;
    int bottom;
    int depth;
    int screenDepth;
    unsigned int size;
    Vertex *v;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 48 bytes shorter */
        x = px * xx + py * yx + pz * zx + tx;
        y = px * xy + py * yy + pz * zy + ty;
        z = px * xz + py * yz + pz * zz + tz;
        w = px * xw + py * yw + pz * zw + tw;
        limit = Larger(width, height);
        if (w < limit)
            return;
        inverse = 1.0f / w;
        screenX = x * inverse;
        screenY = y * inverse;
        screenZ = z * inverse;
        halfX = scaleX * (width * inverse);
        halfY = scaleY * (height * inverse);
        centerX = originX + screenX;
        centerY = originY + screenY;
        outsideX = __builtin_fabsf(screenX) - halfX;
        outsideY = __builtin_fabsf(screenY) - halfY;
        minX = centerX - halfX;
        maxX = centerX + halfX;
        centerZ = originZ + screenZ;
        minY = centerY - halfY;
        maxY = centerY + halfY;
        left = minX;
        top = minY;
        right = maxX;
        bottom = maxY;
        depth = centerZ;
        if (outsideX > clipX)
            return;
        if (outsideY > clipY)
            return;
    } while (0);
    state = (state & ~0x3C) | 4;
    state &= ~3;
    v = Reserve(2, state, view->index);
    if (v == 0)
        return;
    screenDepth = Limit(depth + bias, 0xFFFFFF);
    if (screenDepth < 0)
        screenDepth = 0;
    size = GetTextureSize((state >> 16) & 0x7FF);
    SET_SPRITE(v, left, top, right, bottom, screenDepth, size, color);
}
