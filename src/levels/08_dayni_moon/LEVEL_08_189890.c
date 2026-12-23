/* RAC5 role
 * Symbol: func_189890
 * Name: EnergyBlade_DrawTrails
 * Kind: descriptive
 * Subsystem: Weapons / Energy blade
 * Confidence: high
 * Behavior: Draw callback that turns the queued trail points of the energy
 *   blades into sprites. It empties the queue, transforms every point by the
 *   matrix of its blade, projects it with the camera, drops points that are
 *   too near or outside the clip limits, and writes two vertices with the
 *   color of the point for each sprite. The vertices go to the current vertex
 *   stream and are submitted once per view.
 * Evidence: EnergyBlade_Update LEVEL_08:0x1893A8 installs it when the queue
 *   counter D_00250B00 is zero, and LEVEL_08:0x18A090 and LEVEL_08:0x18A400
 *   append offset, matrix and color records to D_003E5BF8. The texture word
 *   D_003E6B98 is set by the class startup LEVEL_08:0x189828. The projection
 *   and the submit loop are the same as in the lamp glow LEVEL_08:0x19F050.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x189890; one complete USA placement
 */

/* LEVEL_08.REL:0x189890 */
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
    Vec3 offset;
    void *matrix;
    unsigned int color;
} TrailPoint;

extern unsigned int D_0023F334;
extern int D_00250B00;
extern int D_0025A5F8[];
extern unsigned int D_0025A620[];
extern unsigned int D_002EB888[1];
extern int D_002EB890[1];
extern int D_002EB8A8[1];
extern int D_002EB8B0[1];
extern int D_002EB8B8[1];
extern TrailPoint D_003E5BF8[];
extern unsigned int D_003E6B98;

extern int func_0A0A10(unsigned int vertices, int count, int key, int mode, int e, void *extra, unsigned int view);
extern void func_0A13F0(int *width, int *height, int texture);
extern void func_137108(Vec3 *out, void *matrix, Vec3 *v);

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
        unsigned int key = D_003E6B98;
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

void func_189890(Camera *camera)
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
    Vertex *start;
    Vertex *vertex;
    int queued = D_00250B00;
    int room;
    unsigned int i;

    if (queued == 0)
        return;
    D_00250B00 = 0;
    func_0A13F0(&width, &height, (D_003E6B98 >> 16) & 0x7FF);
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
    if (queued < room)
        room = queued;
    for (i = 0; i < room; i++) {
        Vec3 point;
        int left, top, right, bottom, depth;

        func_137108(&point, D_003E5BF8[i].matrix, &D_003E5BF8[i].offset);
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
            float x = Row(point.x, point.y, point.z, 1.0f, m00, m10, m20, m30);
            float y = Row(point.x, point.y, point.z, 1.0f, m01, m11, m21, m31);
            float z = Row(point.x, point.y, point.z, 1.0f, m02, m12, m22, m32);
            float w = Row(point.x, point.y, point.z, 1.0f, m03, m13, m23, m33);
            float inverse, scale, screen_x, screen_y, screen_z, half_width, half_height, over_x, over_y;

            if (w < 0.15f)
                goto next;
            inverse = 1.0f / w;
            screen_x = x * inverse;
            screen_y = y * inverse;
            screen_z = z * inverse;
            scale = inverse * 0.15f;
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
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 51 of 512 words differ */
            vertex->u = 0.0f;
            vertex->v = 0.0f;
            SetPosition(vertex, (float)left, (float)top, (float)depth);
            vertex->r = (float)(D_003E5BF8[i].color & 0xFF) * 0.5f;
            vertex->g = (float)((D_003E5BF8[i].color & 0xFF00) >> 8) * 0.5f;
            vertex->b = (float)((D_003E5BF8[i].color & 0xFF0000) >> 16) * 0.5f;
            vertex->a = (float)((D_003E5BF8[i].color & 0xFF000000) >> 24) * 0.5f;
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 148 of 512 words differ */
                Vertex *second = vertex + 1;

                second->u = texture & 0xFFFF;
                second->v = (texture >> 16) & 0xFFFF;
                second->q = 1.0f;
                second->r = (float)(D_003E5BF8[i].color & 0xFF) * 0.5f;
                second->g = (float)((D_003E5BF8[i].color & 0xFF00) >> 8) * 0.5f;
                second->b = (float)((D_003E5BF8[i].color & 0xFF0000) >> 16) * 0.5f;
                second->a = (float)((D_003E5BF8[i].color & 0xFF000000) >> 24) * 0.5f;
                SetPosition(second, (float)right, (float)bottom, (float)depth);
            } while (0);
        } while (0);
        vertex += 2;
    next:;
    }
    Submit(vertex - start, 1);
}
