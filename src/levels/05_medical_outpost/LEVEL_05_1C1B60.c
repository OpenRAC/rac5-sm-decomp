/* RAC5 role
 * Symbol: func_1C1B60
 * Name: DrawSparkTrails
 * Kind: descriptive
 * Subsystem: effects
 * Confidence: medium
 * Behavior: Draws the particles of one emitter: each particle gets a
 *   camera-facing sprite at its current place, which stops at the hit time and
 *   then fades, and a stretched strip behind it that faces the camera and
 *   widens from tail to head. Sprites fill the free vertex space from the
 *   front, trail strips from the back, and both lists are then submitted.
 * Evidence: Positions are origin plus velocity times age, limited by a
 *   second time field; the camera matrix projects the sprite, two cross
 *   products with the camera position give the strip sides, and func_095FD0 is
 *   called with the sprite state and primitive 2 and with the trail state and
 *   primitive 6.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1C1B60; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1C1B60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    float u, v, q;
    float pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad00[4];
    float speed;
    char pad08[0x30];
    unsigned int spriteColor;
    float spriteSize;
    int depthBias;
    char pad44[8];
    float stretch;
    float tailWidth;
    float headWidth;
    char pad58[8];
    unsigned int trailColor;
    float trailTime;
    float trailGrowth;
    char pad6C[0x3C];
    float fadeRate;
} Settings;

typedef struct {
    char pad00[0x24];
    Vec3 position;
} Light;

typedef struct {
    float age;
    float hitAge;
    char pad08[8];
    Vec3 origin;
    Vec3 velocity;
    char pad28[4];
    Light *light;
} Particle;

typedef struct Block Block;

struct Block {
    Block *next;
    char pad04[8];
    Particle *particles;
    int count;
};

typedef struct {
    char pad00[8];
    Block *blocks;
    char pad0C[0x10];
    Settings *settings;
    char pad20[0x10];
    unsigned int spriteState;
    unsigned int trailState;
} Emitter;

typedef struct {
    float m[4][4];
    char pad40[0x80];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

extern unsigned int D_001DE798;
extern unsigned int D_001E57F4;
extern int D_001FF878[];
extern int D_002884C8[];
extern int D_002884D0[];
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];

extern float sqrtf(float x);
extern Matrix *func_0011C8(void);
extern int func_095FD0(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern Camera *func_096988(unsigned int slot, int alternate);
extern int func_0A22B0(unsigned int texture);
extern int func_0A22E0(unsigned int texture);

/* Aligns the free vertex space and returns its start: sprites are added from there. */
static __inline__ Vertex *BeginVertices(void)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E57F4 & (1 << view)) {
            int aligned = (D_002884C8[view] + 3) & ~3;

            D_002884D0[view] -= aligned - D_002884C8[view];
            D_002884C8[view] = aligned;
        }
    }
    return (Vertex *)D_002884C8[0];
}

/* Aligns the end of the free vertex space and returns it: trails are added backward from there. */
static __inline__ Vertex *BeginTrails(void)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E57F4 & (1 << view))
            D_002884D0[view] = ((D_002884C8[view] + D_002884D0[view]) & ~3) - D_002884C8[view];
    }
    return (Vertex *)(D_002884C8[0] + D_002884D0[0]);
}

static __inline__ unsigned int TextureSize(unsigned int texture)
{
    return func_0A22B0(texture) | (func_0A22E0(texture) << 16);
}

static __inline__ int VertexBytes(int count, unsigned int state)
{
    return count * D_001FF878[(state >> 2) & 15];
}

static __inline__ void ResetMesh(unsigned int view)
{
    D_002884E8[view] = 0;
    D_002884F0[view] = 0;
    D_002884F8[view] = -1;
}

static __inline__ void Advance(int bytes, unsigned int view)
{
    D_002884C8[view] += bytes;
    D_002884D0[view] -= bytes;
}

static __inline__ int TakeBack(int bytes, unsigned int view)
{
    int start = D_002884C8[view] + D_002884D0[view] - bytes;

    D_002884D0[view] -= bytes;
    return start;
}

static __inline__ void EndVertices(int count, int total, unsigned int state, int primitive)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E57F4 & (1 << view)) {
            int vertices = D_002884C8[view];

            ResetMesh(view);
            Advance(VertexBytes(total, state), view);
            func_095FD0(vertices, count, state, primitive, 0, 0, view);
        }
    }
}

static __inline__ void EndTrails(int count, int total, unsigned int state, int primitive)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_001E57F4 & (1 << view)) {
            int vertices;

            ResetMesh(view);
            vertices = TakeBack(VertexBytes(total, state), view);
            func_095FD0(vertices, count, state, primitive, 0, 0, view);
        }
    }
}

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ float Max0(float x)
{
    return (x + Abs(x)) * 0.5f;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - Abs(b - a)) * 0.5f;
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

static __inline__ float InverseSqrt(float x)
{
    return 1.0f / sqrtf(x);
}

static __inline__ float Row(float x, float y, float z, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + d;
}

#define RED(color) (((color) & 0xFF) * 0.5f)
#define GREEN(color) ((((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((((color) & 0xFF000000) >> 24) * 0.5f)

#define SET_VERTEX(vertex, tu, tv, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 223 of 1221 words differ */ \
        Vertex *second = (vertex); \
 \
        second->u = (tu); \
        second->v = (tv); \
        second->q = 1.0f; \
        second->r = RED(color); \
        second->g = GREEN(color); \
        second->b = BLUE(color); \
        second->a = ALPHA(color); \
        second->x = (px); \
        second->y = (py); \
        second->z = (pz); \
        second->w = 1.0f; \
    } while (0)

#define SET_SPRITE(vertex, u0, v0, u1, v1, color, left, top, right, bottom, depth) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 115 of 1221 words differ */ \
        Vertex *first = (vertex); \
 \
        first->u = (u0); \
        first->v = (v0); \
        first->x = (left); \
        first->y = (top); \
        first->z = (depth); \
        first->w = 1.0f; \
        first->r = RED(color); \
        first->g = GREEN(color); \
        first->b = BLUE(color); \
        first->a = ALPHA(color); \
        SET_VERTEX((vertex) + 1, u1, v1, color, right, bottom, depth); \
    } while (0)

/* Writes one vertex of a trail strip from packed texture coordinates and a packed color. */
#define SET_POINT(address, coord, color, px, py, pz) \
    do { \
        Vertex *vertex = (address); \
        vertex->u = ((coord) & 0xFFFF) * 3.0517578125e-05f; \
        vertex->v = (((coord) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        vertex->q = 1.0f; \
        vertex->r = RED(color); \
        vertex->g = GREEN(color); \
        vertex->b = BLUE(color); \
        vertex->a = ALPHA(color); \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
        vertex->w = 1.0f; \
    } while (0)

/* Same, for the first visible vertex of the strip: works on its own copies of the place and the color. */
#define SET_STRIP_START(address, coord, color, px, py, pz) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 19 of 1221 words differ */ \
        Vertex *start = (address); \
        unsigned int tint = (color); \
        Vertex *vertex = start; \
        vertex->u = ((coord) & 0xFFFF) * 3.0517578125e-05f; \
        vertex->v = (((coord) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        vertex->q = 1.0f; \
        vertex->r = RED(tint); \
        vertex->g = GREEN(tint); \
        vertex->b = BLUE(tint); \
        vertex->a = ALPHA(tint); \
        vertex->x = (px); \
        vertex->y = (py); \
        vertex->z = (pz); \
        vertex->w = 1.0f; \
    } while (0)

void func_1C1B60(Emitter *emitter)
{
    Settings *settings = emitter->settings;
    float speed;
    float offsetX, offsetY, offsetZ, clipX, clipY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    Vertex *vertex, *trail;
    Camera *camera;
    Matrix *view;
    unsigned int texture;
    unsigned int textureSize;
    Block *block;

    vertex = BeginVertices();
    trail = BeginTrails();
    speed = settings->speed;
    camera = func_096988(D_001DE798, 0);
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
    texture = (emitter->spriteState >> 16) & 0x7FF;
    textureSize = TextureSize(texture);
    view = func_0011C8();

    for (block = emitter->blocks; block; block = block->next) {
        Particle *particle;
        Particle *last;

        if ((char *)trail - (char *)vertex < block->count * (int)(8 * sizeof(Vertex)))
            break;
        particle = block->particles;
        last = particle + block->count;
        for (; particle != last; particle++) {
            float age = particle->age;
            float tailAge = settings->trailTime + settings->trailGrowth * age;
            float flight = particle->hitAge;
            float originX = particle->origin.x;
            float originY = particle->origin.y;
            float originZ = particle->origin.z;
            float velocityX = particle->velocity.x;
            float velocityY = particle->velocity.y;
            float velocityZ = particle->velocity.z;
            float positionX, positionY, positionZ;
            float tailX, tailY, tailZ;
            float headX, headY, headZ;
            float tailToX, tailToY, tailToZ;
            float headToX, headToY, headToZ;
            float tailSideX, tailSideY, tailSideZ;
            float headSideX, headSideY, headSideZ;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
            float fade;
            float travelled;
            float distance;
            float size;
            float tailDistance;
            float headDistance;
            float amount;
            float stretch;
            float tailWidth;
            float headWidth;
            float tailSquare;
            float headSquare;
            unsigned int spriteColor;
            unsigned int trailColor;
            unsigned int row;
            unsigned int nearCoord;
            unsigned int farCoord;
            float eyeX, eyeY, eyeZ;
            float tailScale, tailAcrossX, tailAcrossY, tailAcrossZ, headScale, headAcrossX, headAcrossY, headAcrossZ;
            float x, y, z, w;
            float inv, extent, rx, ry, cx, cy, cz, ax, ay;
            int left, top, right, bottom, depth;

            /* the sprite stops at the hit and fades out from there */
            if (age < flight) {
                fade = 1.0f;
                flight = age;
            } else {
                amount = age - flight;
                amount *= settings->fadeRate;
                amount = 1.0f - amount;
                amount += Abs(amount);
                fade = amount * 0.5f;
            }
            travelled = flight * speed;
            size = settings->spriteSize * fade;
            positionX = originX + velocityX * travelled;
            positionY = originY + velocityY * travelled;
            positionZ = originZ + velocityZ * travelled;
            if (particle->light) {
                Vec3 *out = &particle->light->position;

                out->x = positionX;
                out->y = positionY;
                out->z = positionZ;
            }
            /* projects the sprite and skips it when it is behind the near plane or off the screen */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 40 bytes longer */
                x = Row(positionX, positionY, positionZ, m00, m10, m20, m30);
                y = Row(positionX, positionY, positionZ, m01, m11, m21, m31);
                z = Row(positionX, positionY, positionZ, m02, m12, m22, m32);
                w = Row(positionX, positionY, positionZ, m03, m13, m23, m33);
                if (w < size)
                    goto streak;
                inv = 1.0f / w;
                x *= inv;
                y *= inv;
                z *= inv;
                extent = size * inv;
                rx = scaleX * extent;
                ry = scaleY * extent;
                cx = offsetX + x;
                cy = offsetY + y;
                cz = offsetZ + z;
                ax = Abs(x) - rx;
                ay = Abs(y) - ry;
                left = (int)(cx - rx);
                top = (int)(cy - ry);
                right = (int)(cx + rx);
                bottom = (int)(cy + ry);
                depth = (int)cz;
                if (clipX < ax)
                    goto streak;
                if (clipY < ay)
                    goto streak;
            } while (0);
            depth = MinInt(depth + settings->depthBias, 0xFFFFFF);
            spriteColor = settings->spriteColor;
            SET_SPRITE(vertex, 0.0f, 0.0f, (float)(textureSize & 0xFFFF), (float)((textureSize >> 16) & 0xFFFF), spriteColor,
                       (float)left, (float)top, (float)right, (float)bottom, (float)depth);
            vertex += 2;
        streak:
            tailDistance = Max0(age - tailAge) * speed;
            distance = flight * speed;
            stretch = (distance - tailDistance) * settings->stretch;
            headDistance = Min(distance + stretch, particle->hitAge * speed);
            tailDistance += stretch;
            tailX = originX + velocityX * tailDistance;
            tailY = originY + velocityY * tailDistance;
            tailZ = originZ + velocityZ * tailDistance;
            headX = originX + velocityX * headDistance;
            headY = originY + velocityY * headDistance;
            headZ = originZ + velocityZ * headDistance;
            eyeX = view->position.x;
            eyeY = view->position.y;
            eyeZ = view->position.z;
            tailWidth = settings->tailWidth;
            headWidth = settings->headWidth;
            /* the trail is a flat strip that turns around its own direction to face the camera */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                tailToX = tailX - eyeX;
                tailToY = tailY - eyeY;
                tailToZ = tailZ - eyeZ;
                tailSideX = tailToY * velocityZ - tailToZ * velocityY;
                tailSideY = tailToZ * velocityX - tailToX * velocityZ;
                tailSideZ = tailToX * velocityY - tailToY * velocityX;
                tailSquare = tailSideX * tailSideX + tailSideY * tailSideY + tailSideZ * tailSideZ;
                if (tailSquare < 2.384185791015625e-07f)
                    goto next;
                headToX = headX - eyeX;
                headToY = headY - eyeY;
                headToZ = headZ - eyeZ;
                headSideX = headToY * velocityZ - headToZ * velocityY;
                headSideY = headToZ * velocityX - headToX * velocityZ;
                headSideZ = headToX * velocityY - headToY * velocityX;
                headSquare = headSideX * headSideX + headSideY * headSideY + headSideZ * headSideZ;
                if (headSquare < 2.384185791015625e-07f)
                    goto next;
                tailScale = tailWidth * InverseSqrt(tailSquare);
                tailAcrossX = tailSideX * tailScale;
                tailAcrossY = tailSideY * tailScale;
                tailAcrossZ = tailSideZ * tailScale;
                headScale = headWidth * InverseSqrt(headSquare);
                headAcrossX = headSideX * headScale;
                headAcrossY = headSideY * headScale;
                headAcrossZ = headSideZ * headScale;
                x0 = tailX - tailAcrossX;
                y0 = tailY - tailAcrossY;
                z0 = tailZ - tailAcrossZ;
                x1 = tailX + tailAcrossX;
                y1 = tailY + tailAcrossY;
                z1 = tailZ + tailAcrossZ;
                x2 = headX - headAcrossX;
                y2 = headY - headAcrossY;
                z2 = headZ - headAcrossZ;
                x3 = headX + headAcrossX;
                y3 = headY + headAcrossY;
                z3 = headZ + headAcrossZ;
            } while (0);
            amount = (1.0f - fade) * 32768.0f;
            row = (int)amount;
            nearCoord = row << 16;
            farCoord = nearCoord | 0x8000;
            trailColor = settings->trailColor;
            trail -= 6;
            /* two triangles, with an invisible vertex at each end of the strip */
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 24 bytes longer */
                SET_POINT(trail, 0x80000000, 0, x0, y0, z0);
                SET_STRIP_START(trail + 1, 0x80000000, trailColor, x0, y0, z0);
                SET_POINT(trail + 2, 0x80008000, trailColor, x1, y1, z1);
                SET_POINT(trail + 3, nearCoord, trailColor, x2, y2, z2);
                SET_POINT(trail + 4, farCoord, trailColor, x3, y3, z3);
                SET_POINT(trail + 5, farCoord, 0, x3, y3, z3);
            } while (0);
        next:
            ;
        }
    }

    {
        int count = vertex - (Vertex *)D_002884C8[0];
        int total = count;

        if (count)
            EndVertices(count, total, emitter->spriteState, 2);
    }
    {
        int count = (Vertex *)(D_002884C8[0] + D_002884D0[0]) - trail;
        int total = count;

        if (count)
            EndTrails(count, total, emitter->trailState, 6);
    }
}
