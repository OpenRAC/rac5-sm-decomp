/* RAC5 role
 * Symbol: func_1C2858
 * Name: DrawMarkerLights
 * Kind: descriptive
 * Subsystem: Graphics / Sprites
 * Confidence: high
 * Behavior: Draw callback for the red marker lights that were queued this
 *   frame. Every queued point is moved a quarter of a unit towards the camera,
 *   projected to the screen and, when it is in front of the camera and inside
 *   the clip range, written as a square sprite of two vertices straight to the
 *   vertex stream. At the end the sprites are submitted as one draw and the
 *   queue counter is cleared.
 * Evidence: LEVEL_08:0x1C2798 fills D_003E8628 with the world positions of
 *   two markers of an object, counts them in D_00251E60 and queues this
 *   function with the draw state D_003E8928. func_0A13F0 returns the texture
 *   size of that state and func_0A0A10 submits the vertices of the stream at
 *   D_002EB888. The function keeps the drawing code of LEVEL_08:0x189890.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C2858; one complete USA placement
 */

/* LEVEL_08.REL:0x1C2858 */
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

#define MARKER_COLOR 0x7F0000FF

extern unsigned int D_0023F334;
extern int D_00251E60;
extern int D_0025A5F8[];
extern unsigned int D_0025A620[];
extern unsigned int D_002EB888[1];
extern unsigned int D_002EB890[1];
extern int D_002EB8A8[1];
extern int D_002EB8B0[1];
extern int D_002EB8B8[1];
extern Vec3 D_003E8628[];
extern unsigned int D_003E8928;

extern float sqrtf(float x);
extern int func_0A0A10(unsigned int vertices, int count, int key, int mode, int e, void *extra, unsigned int view);
extern void func_0A13F0(int *width, int *height, int texture);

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

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    d->x = x;
    d->y = y;
    d->z = z;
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

static __inline__ void AlignStream(unsigned int align)
{
    unsigned int mask = align - 1;
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_0023F334 & (1 << i)) {
            unsigned int start = D_002EB888[i];
            unsigned int aligned = (start + mask) & ~mask;

            D_002EB888[i] = aligned;
            D_002EB890[i] -= aligned - start;
        }
    }
}

static __inline__ int StreamSize(int count, unsigned int key)
{
    return count * D_0025A5F8[(key >> 2) & 15];
}

static __inline__ void Submit(int count, int size)
{
    int total = count * size;

    if (count != 0) {
        unsigned int key = D_003E8928;
        unsigned int i;

        for (i = 0; i < 1; i++) {
            if (D_0023F334 & (1 << i)) {
                unsigned int start = D_002EB888[i];
                unsigned int bytes;

                D_002EB8A8[i] = 0;
                D_002EB8B0[i] = 0;
                D_002EB8B8[i] = -1;
                bytes = StreamSize(total, key);
                D_002EB888[i] += bytes;
                D_002EB890[i] -= bytes;
                func_0A0A10(start, count, key, 2, 0, 0, i);
            }
        }
    }
}

void func_1C2858(Camera *camera, int argument)
{
    const Vec4 *eye = &camera->position;
    int width;
    int height;
    unsigned int texture;
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    Vertex *start;
    Vertex *vertex;
    int room;
    int i;

    func_0A13F0(&width, &height, (D_003E8928 >> 16) & 0x7FF);
    texture = width | (height << 16);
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
    AlignStream(D_0025A620[1]);
    start = (Vertex *)D_002EB888[0];
    vertex = start;
    room = D_002EB890[0] / 2 / D_0025A5F8[1];
    if (room != 0) {
        for (i = 0; i < D_00251E60; i++) {
            Vec3 point;
            int left, top, right, bottom, depth;

            Subtract(&point, (const Vec3 *)eye, &D_003E8628[i]);
            SetLength(&point, 0.25f);
            Add(&point, &point, &D_003E8628[i]);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                float x = Row(point.x, point.y, point.z, 1.0f, m00, m10, m20, m30);
                float y = Row(point.x, point.y, point.z, 1.0f, m01, m11, m21, m31);
                float z = Row(point.x, point.y, point.z, 1.0f, m02, m12, m22, m32);
                float w = Row(point.x, point.y, point.z, 1.0f, m03, m13, m23, m33);
                float inverse, scale, screen_x, screen_y, screen_z, half_width, half_height, over_x, over_y;

                if (w < 0.25f)
                    goto next;
                inverse = 1.0f / w;
                screen_x = x * inverse;
                screen_y = y * inverse;
                screen_z = z * inverse;
                scale = inverse * 0.25f;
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
                    goto next;
            } while (0);
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                vertex->u = 0.0f;
                vertex->v = 0.0f;
                SetPosition(vertex, (float)left, (float)top, (float)depth);
                vertex->r = (float)(MARKER_COLOR & 0xFF) * 0.5f;
                vertex->g = (float)((MARKER_COLOR & 0xFF00) >> 8) * 0.5f;
                vertex->b = (float)((MARKER_COLOR & 0xFF0000) >> 16) * 0.5f;
                vertex->a = (float)((MARKER_COLOR & 0xFF000000) >> 24) * 0.5f;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 28 of 420 words differ */
                    Vertex *second = vertex + 1;

                    second->u = texture & 0xFFFF;
                    second->v = (texture >> 16) & 0xFFFF;
                    second->q = 1.0f;
                    second->r = (float)(MARKER_COLOR & 0xFF) * 0.5f;
                    second->g = (float)((MARKER_COLOR & 0xFF00) >> 8) * 0.5f;
                    second->b = (float)((MARKER_COLOR & 0xFF0000) >> 16) * 0.5f;
                    second->a = (float)((MARKER_COLOR & 0xFF000000) >> 24) * 0.5f;
                    SetPosition(second, (float)right, (float)bottom, (float)depth);
                } while (0);
            } while (0);
            vertex += 2;
            room--;
            if (room <= 0)
                break;
        next:;
        }
    }
    Submit(vertex - start, 1);
    D_00251E60 = 0;
}
