/* RAC5 role
 * Symbol: func_098B08
 * Name: DrawTurnedSprite
 * Kind: descriptive
 * Subsystem: Rendering / Immediate geometry
 * Confidence: high
 * Behavior: Draws a textured rectangle that always faces the screen and is
 *   turned by a given angle at a point of the world. It projects the point
 *   with the matrix of the view, returns when the point is nearer than the
 *   larger side or when the turned rectangle lies outside the view, reserves
 *   four vertices in the pool of the view for the given draw state, limits the
 *   depth plus a bias to 24 bits and writes the four corners with the color
 *   and the size of the texture as texture coordinates.
 * Evidence: The matrix is multiplied with the point and divided by w, the
 *   two axis values multiply the half sides crosswise like a cosine and a sine
 *   and the accepted caller LEVEL_01:0x14FBD8 passes the cosine and the sine
 *   of an angle, the pool words are the ones of the accepted
 *   LEVEL_01:0x09AEB8, and func_0969B0 is DRAW_GetTextureSize.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x098B08; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x098B08 */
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

extern int D_001FF878[];
extern int D_001FF8A0[];
extern int D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];

extern int func_095FD0(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern void func_0969B0(int *width, int *height, int texture);

static __inline__ Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_002884C8[view];
    int mask = D_001FF8A0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_002884D0[view] - (start - cursor);
    int size = D_001FF878[(state >> 2) & 0xF] * count;
    int end;

    if (left < size)
        return 0;
    end = start + size;
    left -= size;
    D_002884E8[view] = 0;
    D_002884F0[view] = 0;
    D_002884F8[view] = -1;
    D_002884D0[view] = left;
    D_002884C8[view] = end;
    if (!func_095FD0(start, count, state, 0, 0, 0, view))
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

#define SET_VERTEX(at, px, py, pz, extent, rgba) \
    do {                                         \
        Vertex *vertex = (at);                   \
                                                 \
        vertex->s = (extent) & 0xFFFF;           \
        vertex->t = ((extent) >> 16) & 0xFFFF;   \
        vertex->q = 1.0f;                        \
        SetColor(vertex, rgba);                  \
        SetPosition(vertex, px, py, pz);         \
    } while (0)

static __inline__ float Larger(float a, float b)
{
    return a > b ? a : b;
}

void func_098B08(View *view, const Vec3 *point, unsigned int state, float width, float height, unsigned int color, float cosine, float sine, int bias)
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
    float cornerX0;
    float cornerY0;
    float cornerX1;
    float cornerY1;
    float cornerX2;
    float cornerY2;
    float cornerX3;
    float cornerY3;
    float centerZ;
    float centerY;
    float wideX;
    float wideY;
    float highX;
    float highY;
    float outsideX;
    float outsideY;
    int x0;
    int y0;
    int x1;
    int y1;
    int x2;
    int y2;
    int x3;
    int y3;
    int depth;
    int screenDepth;
    unsigned int size;
    unsigned int across;
    unsigned int down;
    Vertex *v;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 60 bytes shorter */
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
        wideX = cosine * (scaleX * (width * inverse));
        wideY = sine * (scaleY * (width * inverse));
        highX = sine * (scaleX * (height * inverse));
        highY = cosine * (scaleY * (height * inverse));
        centerX = originX + screenX;
        centerY = originY + screenY;
        outsideX = __builtin_fabsf(screenX) - __builtin_fabsf(wideX) - __builtin_fabsf(highX);
        outsideY = __builtin_fabsf(screenY) - __builtin_fabsf(wideY) - __builtin_fabsf(highY);
        cornerX0 = centerX - wideX - highX;
        cornerY0 = centerY - wideY + highY;
        cornerX1 = centerX - wideX + highX;
        cornerY1 = centerY - wideY - highY;
        cornerX2 = centerX + wideX - highX;
        cornerY2 = centerY + wideY + highY;
        cornerY3 = centerY + wideY - highY;
        cornerX3 = centerX + wideX + highX;
        centerZ = originZ + screenZ;
        x0 = cornerX0;
        y0 = cornerY0;
        x1 = cornerX1;
        y1 = cornerY1;
        x2 = cornerX2;
        y2 = cornerY2;
        x3 = cornerX3;
        y3 = cornerY3;
        depth = centerZ;
        if (outsideX > clipX)
            return;
        if (outsideY > clipY)
            return;
    } while (0);
    v = Reserve(4, state, view->index);
    if (v == 0)
        return;
    screenDepth = Limit(depth + bias, 0xFFFFFF);
    if (screenDepth < 0)
        screenDepth = 0;
    {
        int texture_width;
        int texture_height;

        func_0969B0(&texture_width, &texture_height, (state >> 16) & 0x7FF);
        across = texture_width;
        down = texture_height << 16;
    }
    size = across | down;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        v->s = 0;
        v->t = 0;
        v->q = 1.0f;
        SetColor(v, color);
        SetPosition(v, x0, y0, screenDepth);
        SET_VERTEX(v + 1, x1, y1, screenDepth, down, color);
        SET_VERTEX(v + 2, x2, y2, screenDepth, across, color);
        SET_VERTEX(v + 3, x3, y3, screenDepth, size, color);
    } while (0);
}
