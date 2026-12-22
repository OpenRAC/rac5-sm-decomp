/* RAC5 role
 * Symbol: func_10A7C0
 * Name: DrawTintedGlowParts
 * Kind: descriptive
 * Subsystem: Lightweight / Glow parts
 * Confidence: high
 * Behavior: Queues one 0x90-byte draw record for every part of a group that
 *   lies inside the view. Each part is classified as a sphere of 11 and 22
 *   times its size against the five camera planes and the result is stored in
 *   the part. A visible part gets a color built from the global tint and its
 *   fade value, a scaled copy of its matrix, the clip result of func_060200
 *   and an inverse axis length. The walk of a pool stops when the record space
 *   is full, and func_02AC00 submits the queued records.
 * Evidence: The record space comes from the pointer pair at D_0017B278 plus
 *   0x1A9C, the five planes are read at 0x60 of the camera D_0014ADC0, and
 *   func_029CF8 fills one record while func_02AC00 submits a batch. That the
 *   parts are glow particles is inferred from the tint and fade use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x10A7C0, LEVEL_21.REL + 0x10A7C0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x10A7C0 */
typedef struct Record {
    char data[0x90];
} Record;

typedef struct DrawBuffer {
    char pad0000[0x1A9C];
    Record *next;
    Record *end;
} DrawBuffer;

typedef struct Camera {
    char pad00[0x60];
    float planes[5][4];
} Camera;

typedef struct Part {
    struct Part *next;
    char pad004[0x80];
    float matrix[12];
    char pad0B4[0x1D];
    unsigned char visible;
    char pad0D2[0x146];
    float size;
    char pad21C[0xC];
    float fade;
} Part;

typedef struct Pool {
    struct Pool *next;
    char pad04[8];
    Part **parts;
} Pool;

typedef struct Group {
    char pad00[8];
    Pool *pools;
    char pad0C[0x10];
    int material[6];
    char model[0x2C];
    float scale;
} Group;

extern DrawBuffer D_0017B278;
extern Camera *D_0014ADC0;
extern unsigned int *D_0015B710;

extern float sqrtf(float x);
extern void func_0ECD00(float *a0, void *a1, float *a2, float f12, float f13, float f14);
extern int func_060200(float *center, float w);
extern void func_029CF8(Record *a0, void *a1, void *a2, void *a3, int t0, int t1, float f);
extern void func_02AC00(int a0, Record *a1, int a2, char *a3, int *a4, int a5, int a6);

static __inline__ float Length3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ void Queue(Record *r, void *model, float *axes, float *pos, unsigned int color, int clip, float size)
{
    func_029CF8(r, model, axes, pos, color, clip, size);
}

static __inline__ int ClassifySphere(const float *center, float inner, float outer)
{
    float x = center[0];
    float y = center[1];
    float z = center[2];
    float warn = -inner;
    float limit = -outer;
    int flags = 3;
    const float *plane = D_0014ADC0->planes[0];
    const float *end = D_0014ADC0->planes[5];

    do {
        float d = x * plane[0] + y * plane[1] + z * plane[2] + plane[3];

        if (d < limit)
            return 0;
        if (d < warn)
            flags &= ~1;
        plane += 4;
    } while (plane != end);
    return flags;
}

static __inline__ unsigned int Pack(int r, int g, int b)
{
    unsigned int low = (g << 8) | 0xFF000000;
    unsigned int high = (b << 16) | low;

    return high | r;
}

void func_10A7C0(Group *g)
{
    float matrix[12];
    char *model = g->model;
    int *material = g->material;
    float scale = g->scale;
    unsigned int tint = *D_0015B710;
    float red = (float)((int)(tint & 0xFF) - 0xFF);
    float green = (float)((tint >> 8) & 0xFF);
    float blue = (float)((tint >> 16) & 0xFF);
    Record *first = D_0017B278.next;
    Record *last = first + (D_0017B278.end - D_0017B278.next);
    Record *record = first;

    if (first < last) {
        Pool *pool;
        int count;

        for (pool = g->pools; pool != 0; pool = pool->next) {
            Part *part;

            for (part = *pool->parts; part != 0; part = part->next) {
                float inner = part->size * 11.0f;
                float size;
                unsigned int color;

                part->visible = ClassifySphere(part->matrix + 9, inner, part->size * 22.0f);
                if ((part->visible & 1) == 0)
                    continue;
                color = Pack((int)(red * part->fade + 255.0f), (int)(green * part->fade), (int)(blue * part->fade));
                func_0ECD00(matrix, 0, part->matrix, scale, scale, scale);
                size = 1.0f / Length3(matrix + 6);
                Queue(record, model, matrix, matrix + 9, color, func_060200(part->matrix + 9, inner), size);
                record++;
                if (record == last)
                    break;
            }
        }
        count = record - first;
        D_0017B278.next = D_0017B278.next + count;
        if (count > 0)
            func_02AC00(0, first, count, model, material, 0, 0);
    }
}
