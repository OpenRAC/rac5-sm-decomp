/* RAC5 role
 * Symbol: func_128320
 * Name: DrawVisibleScaledInstances
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Walks a list of arrays of 0xA4-byte entries, each with its own
 *   scale and a transform. For each entry scales the transform by the entry's
 *   scale times the batch scale, moves the center of the model's bounding
 *   sphere through it and tests the sphere against the view volume. Every
 *   visible entry fills one 0x90-byte record of the shared pool D_0017B278
 *   with the matrix, position, light value, test result and inverse scale; an
 *   array is left early when the pool is full. Finally advances the pool
 *   cursor and submits the used records with the model stored inside the
 *   batch.
 * Evidence: func_0EABF0 multiplies a vector by a 4x3 matrix, func_060200
 *   packs a position and a radius for the view volume test, func_029CF8 fills
 *   the record and func_02AC00 submits the range. Same structure as
 *   LEVEL_15:0x121198, which uses unscaled entries.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x128320, LEVEL_21.REL + 0x128320; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x128320 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mat43 {
    Vec3 axis[3];
    Vec3 pos;
} Mat43;

typedef struct Sphere {
    Vec3 pos;
    float radius;
} Sphere;

typedef struct Model {
    int w00;
    Sphere bound;
} Model;

typedef struct Instance {
    char pad_00[0x90];
} Instance;

typedef struct Pool {
    char pad_00[0x1A9C];
    Instance *cur;
    Instance *end;
} Pool;

typedef struct Entry {
    int w00;
    float scale;
    char pad_08[0x18];
    Mat43 transform;
    char pad_50[0x54];
} Entry;

typedef struct Node {
    struct Node *next;
    char pad_04[8];
    Entry *entries;
    int count;
} Node;

typedef struct Batch {
    char pad_00[8];
    Node *nodes;
    char pad_0C[0x10];
    Model model;
    char pad_30[0x18];
    float scale;
    char pad_4C[0x80];
    int slots[1];
} Batch;

typedef struct Scene {
    int light;
} Scene;

extern Pool D_0017B278;
extern Scene *D_0015B710;

extern float sqrtf(float x);
extern void func_0ECD00(Mat43 *out, void *unused, Mat43 *in, float sx, float sy, float sz);
extern void func_0EABF0(float *out, float *m, float *v);
extern int func_060200(void *src, float w);
extern void func_029CF8(void *rec, void *model, void *axes, void *pos, int light, int mode, float inv);
extern void func_02AC00(int a0, int a1, int a2, char *a3, int *a4, int a5, int a6);

static __inline__ float Len(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleMatrix(Mat43 *out, Mat43 *in, float k)
{
    func_0ECD00(out, 0, in, k, k, k);
}

static __inline__ void Scale(Vec3 *o, float k, Vec3 *v)
{
    o->x = k * v->x;
    o->y = k * v->y;
    o->z = k * v->z;
}

void func_128320(Batch *b)
{
    Vec3 center;
    Mat43 m;
    Vec3 pos;
    Instance *start;
    Instance *end;
    Instance *p;
    Model *model;
    Sphere *bound;
    int *slots;
    float scale;
    float radius;
    int light;
    int count;
    Node *n;
    Entry *e;
    Entry *last;
    int mode;
    float inv;

    model = &b->model;
    slots = b->slots;
    scale = b->scale;
    inv = 1.0f / scale;
    bound = &model->bound;
    Scale(&center, inv, &bound->pos);
    radius = bound->radius;
    start = D_0017B278.cur;
    end = start + (D_0017B278.end - start);
    light = D_0015B710->light;
    p = start;
    if (p < end) {
        for (n = b->nodes; n != 0; n = n->next) {
            e = n->entries;
            last = e + n->count;
            for (; e != last; e++) {
                float size = e->scale;
                float r = size * radius;

                ScaleMatrix(&m, &e->transform, size * scale);
                func_0EABF0(&pos.x, &m.axis[0].x, &center.x);
                mode = ((int (*)(void *, float))func_060200)(&pos, r);
                if (mode != 0) {
                    inv = 1.0f / Len(&m.axis[2]);
                    func_029CF8(p, model, &m, &m.pos, light, mode, inv);
                    p++;
                    if (p == end) {
                        break;
                    }
                }
            }
        }
        count = p - start;
        D_0017B278.cur += count;
        if (count > 0) {
            func_02AC00(0, (int)start, count, (char *)model, slots, 0, 0);
        }
    }
}
