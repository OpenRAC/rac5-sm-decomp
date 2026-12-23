/* RAC5 role
 * Symbol: func_176D50
 * Name: DrawBoltGlows
 * Kind: inferred
 * Subsystem: Weapons / Effects
 * Confidence: medium
 * Behavior: Draws a red glowing sprite for every record in the lists of a
 *   group. The sprite lies a quarter of the length of the record ahead along
 *   its direction and a little higher the longer it lives. It is projected
 *   with the matrix of the current view, skipped when it is nearer than one
 *   unit or outside the clip limits, and gets more transparent with a small
 *   size on the screen. The corners are written directly into the vertex pool,
 *   which is aligned first, and the written vertices are added to the open
 *   mesh of the view or start a new one.
 * Evidence: Every record has 0x44 bytes with a direction at 0x0C, a position
 *   at 0x24, a life value at 0x38 and a length at 0x40. func_0986F8 starts a
 *   new mesh with the texture from D_002B2C40. func_02A1E8 is asked for flag
 *   4, which swaps left and right as in a mirrored picture. The function is
 *   only referenced from a table at LEVEL_03 0x20778C; that the records are
 *   weapon bolts is an assumption from their shape.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x176D50; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x176D50 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct {
    float m[4][4];
    char pad40[0x80];
    float centerX;
    float centerY;
    float centerZ;
    float clipX;
    float clipY;
    float sizeX;
    float sizeY;
} View;

typedef struct {
    char pad00[0xC];
    Vec3 direction;
    char pad18[0xC];
    Vec3 position;
    char pad30[8];
    float life;
    char pad3C[4];
    float length;
} Bolt;

typedef struct Batch {
    struct Batch *next;
    char pad04[8];
    Bolt *bolts;
    int count;
} Batch;

typedef struct {
    char pad00[8];
    Batch *batches;
} Group;

typedef struct {
    char pad00[0xA];
    unsigned short count;
} Mesh;

typedef struct {
    char pad00[0x1C];
    int glow;
} Textures;

extern int D_0020EAF4;
extern int D_00229878[];
extern Textures D_002B2C40;
extern int D_002B7488[];
extern int D_002B7490[];
extern Mesh *D_002B7498[];
extern int D_002B74A8[];
extern int D_002B74B0[];
extern int D_002B74B8[];

extern float sqrtf(float x);
extern int func_02A1E8(int flag);
extern int func_0986F8(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern View *func_0990B0(int a, int b);
extern void func_0990D8(int *width, int *height, int texture);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline unsigned int GetTextureSize(int texture)
{
    int width;
    int height;

    func_0990D8(&width, &height, texture);
    return width | (height << 16);
}

static inline void AlignPools(int align)
{
    int mask = align - 1;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int bit = 1 << i;

        if (D_0020EAF4 & bit) {
            int cursor = D_002B7488[i];
            int start = (cursor + mask) & ~mask;

            D_002B7488[i] = start;
            D_002B7490[i] -= start - cursor;
        }
    }
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return;
    }
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void SetPosition(Vertex *v, int x, int y, int z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

static inline void SetColor(Vertex *v, unsigned int color)
{
    v->color[0] = (float)(color & 0xFF) * 0.5f;
    v->color[1] = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->color[2] = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->color[3] = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

/* Fills the vertex of the lower right corner, which carries the size of the texture. */
#define SET_LAST_VERTEX(at, px, py, pz, extent, rgba) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 9 of 609 words differ */ \
        Vertex *last = (at);                          \
                                                      \
        last->s = (extent) & 0xFFFF;                  \
        last->t = ((extent) >> 16) & 0xFFFF;          \
        last->q = 1.0f;                               \
        SetColor(last, rgba);                         \
        SetPosition(last, px, py, pz);                \
    } while (0)

#define SET_SPRITE(v, ax, ay, bx, by, depth, extent, rgba)     \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 76 of 609 words differ */ \
        (v)->s = 0;                                            \
        (v)->t = 0;                                            \
        SetPosition(v, ax, ay, depth);                         \
        SetColor(v, rgba);                                     \
        SET_LAST_VERTEX((v) + 1, bx, by, depth, extent, rgba); \
    } while (0)

static inline int Min(int a, int b)
{
    return a < b ? a : b;
}

static inline int Max(int a, int b)
{
    return a > b ? a : b;
}

static inline void Submit(int count, int state)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int bit = 1 << i;

        if (D_0020EAF4 & bit) {
            int size;

            if (state == D_002B74A8[i] && D_002B74B0[i] == 0 && D_002B74B8[i] == 0) {
                D_002B7498[i]->count += count;
            } else if (!func_0986F8(D_002B7488[i], count, state, 0, 0, 0, i)) {
                return;
            }
            size = count * D_00229878[(state >> 2) & 0xF];
            D_002B74A8[i] = state;
            D_002B74B0[i] = 0;
            D_002B74B8[i] = 0;
            D_002B7488[i] += size;
            D_002B7490[i] -= size;
        }
    }
}

void func_176D50(Group *group)
{
    Vertex *start;
    Vertex *limit;
    int texture;
    unsigned int extent;
    View *view;
    Vertex *vertex;
    Batch *batch;
    int written;
    int count;
    float centerX, centerY, centerZ, clipX, clipY, sizeX, sizeY;
    float m00, m01, m02, m03, m10, m11, m12, m13;
    float m20, m21, m22, m23, m30, m31, m32, m33;

    AlignPools(4);
    start = (Vertex *)D_002B7488[0];
    vertex = start;
    limit = vertex + (unsigned int)D_002B7490[0] / (2 * sizeof(Vertex)) * 2;
    texture = D_002B2C40.glow;
    extent = GetTextureSize(texture);
    view = func_0990B0(0, 0);
    centerX = view->centerX;
    centerY = view->centerY;
    centerZ = view->centerZ;
    clipX = view->clipX;
    clipY = view->clipY;
    sizeX = view->sizeX;
    sizeY = view->sizeY;
    m00 = view->m[0][0];
    m01 = view->m[0][1];
    m02 = view->m[0][2];
    m03 = view->m[0][3];
    m10 = view->m[1][0];
    m11 = view->m[1][1];
    m12 = view->m[1][2];
    m13 = view->m[1][3];
    m20 = view->m[2][0];
    m21 = view->m[2][1];
    m22 = view->m[2][2];
    m23 = view->m[2][3];
    m30 = view->m[3][0];
    m31 = view->m[3][1];
    m32 = view->m[3][2];
    m33 = view->m[3][3];
    for (batch = group->batches; batch != 0; batch = batch->next) {
        int room = limit - vertex;
        int used = batch->count;
        Bolt *bolt;
        Bolt *end;

        if (room < used * 2) {
            used = room / 2;
        }
        bolt = batch->bolts;
        end = bolt + used;
        for (; bolt != end; bolt++) {
            Vec3 direction;
            float distance;
            float life;
            float px, py, pz;
            float x, y, z, w;
            float inverse, screenX, screenY, halfX, halfY, overX, overY;
            int left, top, right, bottom, depth;
            int alpha;
            unsigned int color;

            Copy(&direction, &bolt->direction);
            Normalize(&direction);
            distance = bolt->length * 0.25f;
            life = bolt->life + 1.0f;
            px = distance * direction.x + bolt->position.x;
            py = distance * direction.y + bolt->position.y + life * 0.1f;
            pz = distance * direction.z + bolt->position.z;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 171 of 609 words differ */
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                z = px * m02 + py * m12 + pz * m22 + m32;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < 1.0f) {
                    goto next;
                }
                inverse = 1.0f / w;
                halfX = sizeX * inverse;
                screenX = x * inverse;
                screenY = y * inverse;
                left = centerX + screenX - halfX;
                overX = __builtin_fabsf(screenX) - halfX;
                depth = centerZ + z * inverse;
                halfY = sizeY * inverse;
                top = centerY + screenY - halfY;
                overY = __builtin_fabsf(screenY) - halfY;
                right = centerX + screenX + halfX;
                bottom = centerY + screenY + halfY;
                if (overX > clipX || overY > clipY) {
                    goto next;
                }
            } while (0);
            alpha = (func_02A1E8(4) ? left - right : right - left) * 32 - 256;
            if (alpha > 0) {
                alpha = Min(alpha, 255);
                depth = Max(depth - 100, 0);
                color = (int)(alpha * (life * 0.25f + 0.5f)) << 24 | 0x8000FF;
                SET_SPRITE(vertex, left, top, right, bottom, depth, extent, color);
                vertex += 2;
            }
        next:;
        }
    }
    written = vertex - start;
    count = written;
    if (written != 0) {
        Submit(count, texture << 16 | 0x80001044);
    }
}
