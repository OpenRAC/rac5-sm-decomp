/* RAC5 role
 * Symbol: func_0F8DE0
 * Name: DrawGlowingGroup
 * Kind: descriptive
 * Subsystem: Lightweight / Group drawing
 * Confidence: high
 * Behavior: Queues one 0x90-byte draw record for every visible part of a
 *   lightweight group. Each part matrix is scaled by the group scale, the
 *   center of the bounding sphere is moved into place and its distance decides
 *   the alpha: full below the near distance, fading to nothing at the far
 *   distance from func_133D80, and skipped beyond it. Parts rejected by
 *   func_060200 are skipped, the others receive the current glow value from
 *   the curve at D_002A8B5C. func_02AC00 submits the queued records.
 * Evidence: The record space comes from the pointer pair at D_0017B278 plus
 *   0x1A9C, func_029CF8 fills one record and func_02AC00 submits a batch. The
 *   low three bytes of the word behind D_0015B710 are the tint and the
 *   computed alpha is the top byte. The original group class is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F8DE0, LEVEL_21.REL + 0x0F8DE0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F8DE0 */
typedef struct Record {
    char data[0x90];
} Record;

typedef struct DrawBuffer {
    char pad0000[0x1A9C];
    Record *next;
    Record *end;
} DrawBuffer;

typedef struct Shape {
    char pad00[0x4C];
    float radius;
} Shape;

typedef struct Part {
    float matrix[12];
    char pad30[0xC];
    Shape *shape;
    float glow;
    char pad44[0x10];
} Part;

typedef struct Pool {
    struct Pool *next;
    char pad04[8];
    Part *parts;
    int count;
} Pool;

typedef struct Sphere {
    float center[3];
    float radius;
} Sphere;

typedef struct Group {
    char pad00[8];
    Pool *pools;
    char pad0C[0x10];
    char model[4];
    Sphere bounds;
    char pad30[0x18];
    float scale;
    char pad4C[0x80];
    int material[2];
} Group;

typedef struct Curve {
    void *segments;
} Curve;

typedef struct Query {
    int index;
    float t;
} Query;

typedef struct GlowState {
    Curve curve;
    char pad04[8];
    Query query;
} GlowState;

extern DrawBuffer D_0017B278;
extern GlowState D_002A8B5C;
extern unsigned int *D_0015B710;
extern float D_0015DFA0;

extern float sqrtf(float x);
extern float func_130100(Curve *cv, Query *q);
extern float func_133D80(void);
extern void func_0ECD00(float *a0, void *a1, float *a2, float f12, float f13, float f14);
extern void func_0EABF0(float *a0, float *a1, float *a2);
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

void func_0F8DE0(Group *g)
{
    float matrix[12];
    float center[3];
    char *model = g->model;
    int *material = g->material;
    Sphere *bounds = &g->bounds;
    float scale = g->scale;
    float glow = func_130100(&D_002A8B5C.curve, &D_002A8B5C.query);
    unsigned int tint = *D_0015B710 & 0xFFFFFF;
    float farDistance = func_133D80();
    float nearDistance = D_0015DFA0;
    float fade = 255.9f / (farDistance - nearDistance);
    Record *first = D_0017B278.next;
    Record *last = first + (D_0017B278.end - D_0017B278.next);
    Record *record = first;

    if (first < last) {
        Pool *pool;
        int count;

        for (pool = g->pools; pool != 0; pool = pool->next) {
            Part *part = pool->parts;
            Part *stop = part + pool->count;

            for (; part != stop; part++) {
                float radius;
                float distance;
                float size;
                unsigned int color;
                int visible;
                int alpha;

                func_0ECD00(matrix, 0, part->matrix, scale, scale, scale);
                func_0EABF0(center, part->matrix, bounds->center);
                radius = part->shape->radius * bounds->radius;
                distance = Length3(center) - radius;
                if (distance > farDistance)
                    continue;
                visible = func_060200(center, radius);
                if (visible == 0)
                    continue;
                if (distance < nearDistance)
                    alpha = 0xFF;
                else
                    alpha = (int)((farDistance - distance) * fade);
                color = tint | (alpha << 24);
                size = 1.0f / Length3(matrix + 6);
                part->glow = glow;
                Queue(record, model, matrix, matrix + 9, color, visible, size);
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
