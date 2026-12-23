/* RAC5 role
 * Symbol: func_155F48
 * Name: DrawPointGlows
 * Kind: descriptive
 * Subsystem: Multiplayer / Effects
 * Confidence: high
 * Behavior: Draws one small red glow sprite for every point that was
 *   collected during the frame. Each point is moved 0.25 units toward the
 *   camera, projected with the matrix of the view, and skipped when it is too
 *   near or outside the clip limits. The sprite is written directly into the
 *   vertex pool of the view as two corners with a fixed colour and a size of
 *   0.25, and stops when the pool is full. At the end the written vertices are
 *   submitted for every active view and the list of points is emptied.
 * Evidence: LEVEL_19 0x155E68 fills D_002E5410 with two joint positions of
 *   an actor and registers this function as the draw callback of both players.
 *   D_002E5710 is the texture state set in 0x155E00. D_002542D0 and D_002542D8
 *   are the write position and the free size of the pool of each view, and
 *   func_0899A0 submits a draw. The alpha of 63.5 and the red of 127.5 are
 *   written as constants. Which actor owns the points is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x155F48; one complete USA placement
 */

/* LEVEL_19.REL:0x155F48 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    float m[4][4];
    char pad40[0x30];
    Vec3 position;
    char pad7C[0x44];
    float centerX;
    float centerY;
    float centerZ;
    float clipX;
    float clipY;
    float sizeX;
    float sizeY;
    char padDC[4];
    unsigned int index;
} View;

extern int D_001A55C4;
extern int D_001BEF60;
extern int D_001C68A8[];
extern int D_001C68D0[];
extern int D_002542D0[];
extern int D_002542D8[];
extern int D_002542F0[];
extern int D_002542F8[];
extern int D_00254300[];
extern Vec3 D_002E5410[];
extern unsigned int D_002E5710;

extern float sqrtf(float x);
extern void func_08A380(int *width, int *height, int texture);
extern int func_0899A0(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);

/* The first corner of a sprite has no perspective value, the last one carries it for both. */
#define SET_FIRST_CORNER(at, tu, tv, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 14 of 427 words differ */ \
        (at)->u = (tu); \
        (at)->v = (tv); \
        (at)->x = (px); \
        (at)->y = (py); \
        (at)->z = (pz); \
        (at)->w = 1.0f; \
        (at)->red = 127.5f; \
        (at)->green = 0.0f; \
        (at)->blue = 0.0f; \
        (at)->alpha = 63.5f; \
    } while (0)

#define SET_LAST_CORNER(at, tu, tv, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 9 of 427 words differ */ \
        (at)->u = (tu); \
        (at)->v = (tv); \
        (at)->x = (px); \
        (at)->y = (py); \
        (at)->z = (pz); \
        (at)->q = 1.0f; \
        (at)->red = 127.5f; \
        (at)->green = 0.0f; \
        (at)->blue = 0.0f; \
        (at)->alpha = 63.5f; \
        (at)->w = 1.0f; \
    } while (0)

/* The last corner takes the size of the texture as its texture position. */
#define SET_LAST_TEXTURED_CORNER(at, extent, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 9 of 427 words differ */ \
        SET_LAST_CORNER(at, (extent) & 0xFFFF, ((extent) >> 16) & 0xFFFF, px, py, pz); \
    } while (0)

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline unsigned int GetTextureSize(int texture)
{
    int width;
    int height;

    func_08A380(&width, &height, texture);
    return width | (height << 16);
}

static inline void AlignPools(int align)
{
    int mask = align - 1;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        int bit = 1 << i;

        if (D_001A55C4 & bit) {
            int cursor = D_002542D0[i];
            int start = (cursor + mask) & ~mask;

            D_002542D0[i] = start;
            D_002542D8[i] -= start - cursor;
        }
    }
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f) {
        return;
    }
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Submit(int count, unsigned int state)
{
    unsigned int i;

    for (i = 0; i < 2; i++) {
        int bit = 1 << i;

        if (D_001A55C4 & bit) {
            int data = D_002542D0[i];
            int size;

            D_002542F0[i] = 0;
            D_002542F8[i] = 0;
            D_00254300[i] = -1;
            size = count * D_001C68A8[(state >> 2) & 0xF];
            D_002542D0[i] = data + size;
            D_002542D8[i] -= size;
            func_0899A0(data, count, state, 2, 0, 0, i);
        }
    }
}

void func_155F48(View *view, void *context)
{
    const Vec3 *camera = &view->position;
    unsigned int size = GetTextureSize((D_002E5710 >> 16) & 0x7FF);
    float centerX = view->centerX;
    float centerY = view->centerY;
    float centerZ = view->centerZ;
    float clipX = view->clipX;
    float clipY = view->clipY;
    float sizeX = view->sizeX;
    float sizeY = view->sizeY;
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
    Vertex *start;
    Vertex *vertex;
    int room;
    int written;
    int count;
    int i;

    AlignPools(D_001C68D0[1]);
    room = (unsigned int)D_002542D8[view->index] / 2 / D_001C68A8[1];
    start = (Vertex *)D_002542D0[view->index];
    vertex = start;
    if (room == 0) {
        return;
    }
    for (i = 0; i < D_001BEF60; i++) {
        Vec3 position;
        Vertex *corner;
        float px;
        float py;
        float pz;
        float x;
        float y;
        float z;
        float w;
        float inverse;
        float screenX;
        float screenY;
        float scale;
        float halfX;
        float halfY;
        float overX;
        float overY;
        int left;
        int top;
        int right;
        int bottom;
        int depth;

        position.x = camera->x - D_002E5410[i].x;
        position.y = camera->y - D_002E5410[i].y;
        position.z = camera->z - D_002E5410[i].z;
        SetLength(&position, 0.25f);
        position.x += D_002E5410[i].x;
        position.y += D_002E5410[i].y;
        position.z += D_002E5410[i].z;
        px = position.x;
        py = position.y;
        pz = position.z;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
            x = px * m00 + py * m10 + pz * m20 + m30;
            y = px * m01 + py * m11 + pz * m21 + m31;
            z = px * m02 + py * m12 + pz * m22 + m32;
            w = px * m03 + py * m13 + pz * m23 + m33;
            if (w < 0.25f) {
                goto next;
            }
            inverse = 1.0f / w;
            scale = inverse * 0.25f;
            screenX = x * inverse;
            screenY = y * inverse;
            halfX = sizeX * scale;
            halfY = sizeY * scale;
            left = centerX + screenX - halfX;
            top = centerY + screenY - halfY;
            right = centerX + screenX + halfX;
            bottom = centerY + screenY + halfY;
            depth = centerZ + z * inverse;
            overX = __builtin_fabsf(screenX) - halfX;
            overY = __builtin_fabsf(screenY) - halfY;
            if (overX > clipX || overY > clipY) {
                goto next;
            }
        } while (0);
        SET_FIRST_CORNER(vertex, 0.0f, 0.0f, left, top, depth);
        corner = vertex + 1;
        SET_LAST_TEXTURED_CORNER(corner, size, right, bottom, depth);
        vertex += 2;
        room--;
        if (room <= 0) {
            break;
        }
    next:;
    }
    written = vertex - start;
    count = written;
    if (written != 0) {
        Submit(count, D_002E5710);
    }
    D_001BEF60 = 0;
}
