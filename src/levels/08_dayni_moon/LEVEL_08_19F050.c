/* RAC5 role
 * Symbol: func_19F050
 * Name: DrawLampGlows
 * Kind: descriptive
 * Subsystem: Level objects / Lamps
 * Confidence: medium
 * Behavior: Draw callback that aligns the vertex stream and writes one glow
 *   sprite for every lit lamp within 80 units of the camera. Each sprite sits
 *   one unit in front of the lamp toward the camera, is skipped when it lies
 *   off the screen or too deep, and has a fixed orange color. The sprites are
 *   then submitted with the texture key D_003E6EAC and the stream pointers are
 *   advanced.
 * Evidence: The accepted function LEVEL_08:0x19EE78 queues this function
 *   while D_00251084 is set, and LEVEL_08:0x19EFE0 builds the texture key next
 *   to the lamp configuration. func_0A13F0 returns the texture size,
 *   func_137108 transforms the local lamp point D_0026E250, and func_0A0A10
 *   submits the vertices of the stream D_002EB888. That the objects are lamps
 *   is taken from the sibling's names.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19F050; one complete USA placement
 */

/* LEVEL_08.REL:0x19F050 */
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
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    Matrix matrix;
    unsigned char pad40[0x24];
    unsigned int flags;
    unsigned char pad68[0x18];
} Lamp;

typedef struct {
    unsigned char pad00[0xC];
    Lamp *lamps;
    unsigned char pad10[0x20];
    int count;
} LampList;

extern unsigned int D_0023F334;
extern unsigned char D_00251084;
extern unsigned int D_0025A5F8[];
extern unsigned int D_0025A620[];
extern Vec3 D_0026E250;
extern unsigned int D_002EB888[1];
extern unsigned int D_002EB890[1];
extern int D_002EB8A8[1];
extern int D_002EB8B0[1];
extern int D_002EB8B8[1];
extern unsigned int D_003E6EAC;

extern float sqrtf(float x);
extern int func_0A0A10(unsigned int vertices, int count, int key, int mode, int e, void *extra, unsigned int view);
extern void func_0A13F0(int *width, int *height, int texture);
extern void func_137108(Vec3 *out, Matrix *matrix, Vec3 *v);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Row(float x, float y, float z, float w, float a, float b, float c, float d)
{
    return x * a + y * b + z * c + w * d;
}

static __inline__ float DistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float one = 1.0f;
    float length;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    inverse = one / length;
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static __inline__ void SetColor(Vertex *vertex, float r, float g, float b, float a)
{
    vertex->r = r;
    vertex->g = g;
    vertex->b = b;
    vertex->a = a;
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
        unsigned int key = D_003E6EAC;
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

void func_19F050(Camera *camera, LampList *list)
{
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
    const Vec4 *eye = &camera->position;
    Vertex *start;
    Vertex *vertex;
    Lamp *lamp;
    Lamp *end;
    int room;

    D_00251084 = 1;
    func_0A13F0(&width, &height, (D_003E6EAC >> 16) & 0x7FF);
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
    end = list->lamps + list->count;
    for (lamp = list->lamps; lamp != end && room > 0; lamp++) {
        Vec3 center;
        Vec3 point;
        int left, top, right, bottom, depth;

        if (!(lamp->flags & 1))
            continue;
        if (DistanceSquared(&lamp->matrix.position, eye) > 6400.0f)
            continue;
        func_137108(&center, &lamp->matrix, &D_0026E250);
        Subtract(&point, eye, &center);
        Normalize(&point);
        Add(&point, &point, &center);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 132 of 460 words differ */
            float x = Row(point.x, point.y, point.z, 1.0f, m00, m10, m20, m30);
            float y = Row(point.x, point.y, point.z, 1.0f, m01, m11, m21, m31);
            float z = Row(point.x, point.y, point.z, 1.0f, m02, m12, m22, m32);
            float w = Row(point.x, point.y, point.z, 1.0f, m03, m13, m23, m33);
            float inverse, screen_x, screen_y, screen_z, half_width, half_height, over_x, over_y;

            if (w < 1.0f)
                goto next;
            inverse = 1.0f / w;
            screen_x = x * inverse;
            screen_y = y * inverse;
            screen_z = z * inverse;
            half_width = scaleX * inverse;
            half_height = scaleY * inverse;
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
        if (depth >= 80000)
            goto next;
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            vertex->u = 0.0f;
            vertex->v = 0.0f;
            vertex->x = left;
            vertex->y = top;
            vertex->z = depth;
            vertex->w = 1.0f;
            vertex->r = 127.5f;
            vertex->g = 63.5f;
            vertex->b = 0.0f;
            vertex->a = 80.0f;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 45 of 460 words differ */
                Vertex *second = vertex + 1;

                second->u = texture & 0xFFFF;
                second->v = (texture >> 16) & 0xFFFF;
                second->q = 1.0f;
                second->r = 127.5f;
                second->g = 63.5f;
                second->b = 0.0f;
                second->a = 80.0f;
                second->x = right;
                second->y = bottom;
                second->z = depth;
                second->w = 1.0f;
            } while (0);
        } while (0);
        vertex += 2;
        room--;
    next:;
    }
    Submit(vertex - start, 1);
}
