/* RAC5 role
 * Symbol: func_121198
 * Name: DrawVisibleModelInstances
 * Kind: descriptive
 * Subsystem: Rendering / Lightweight models
 * Confidence: high
 * Behavior: Walks a list of arrays of 0x88-byte entries, each starting with
 *   a transform. Scales the transform, moves the model's center through it and
 *   tests the resulting sphere against the view volume. Every visible entry
 *   fills one 0x90-byte instance record of the shared pool D_0017B278 with the
 *   matrix, position, light value, test result and inverse scale; an array is
 *   left early when the pool is full. Finally advances the pool cursor and
 *   submits the used records with the model.
 * Evidence: func_0EABF0 multiplies a vector by a 4x3 matrix, func_060238
 *   returns the view volume result, func_029CF8 fills the instance record and
 *   func_02AC00 submits the range. Only the record fields read here are
 *   established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x121198, LEVEL_21.REL + 0x121198; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x121198 */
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

typedef struct Instance {
    char pad_00[0x90];
} Instance;

typedef struct Pool {
    char pad_0000[0x1A9C];
    Instance *cur;
    Instance *end;
} Pool;

typedef struct Entry {
    Mat43 transform;
    char pad_30[0x58];
} Entry;

typedef struct Node {
    struct Node *next;
    char pad_04[8];
    Entry *entries;
    unsigned int count;
} Node;

typedef struct Model {
    int w00;
    Vec3 center;
} Model;

typedef struct Bound {
    char pad_00[0xC];
    float size;
    float scale;
} Bound;

typedef struct Batch {
    char pad_00[8];
    Node *nodes;
    char pad_0C[0x10];
    Model *model;
    int slots[6];
    Bound *bound;
    char pad_3C[4];
    float scale;
} Batch;

typedef struct Scene {
    int light;
} Scene;

extern Pool D_0017B278;
extern Scene *D_0015B710;

extern float sqrtf(float x);
extern void func_0ECD00(Mat43 *out, void *unused, Mat43 *in, float sx, float sy, float sz);
extern void func_0EABF0(float *out, float *m, float *v);
extern int func_060238(float *sphere);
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

void func_121198(Batch *b)
{
    Sphere sphere;
    Mat43 m;
    Instance *start;
    Instance *end;
    Instance *p;
    Model *model;
    int *slots;
    float *center;
    float scale;
    int light;
    int count;
    Node *n;
    Entry *e;
    Entry *last;
    int mode;
    float inv;

    start = D_0017B278.cur;
    end = start + (D_0017B278.end - start);
    model = b->model;
    slots = b->slots;
    center = &model->center.x;
    scale = b->scale;
    sphere.radius = b->bound->size * b->bound->scale;
    light = D_0015B710->light;
    p = start;
    if (p < end) {
        for (n = b->nodes; n != 0; n = n->next) {
            e = n->entries;
            last = e + n->count;
            for (; e != last; e++) {
                ScaleMatrix(&m, &e->transform, scale);
                func_0EABF0(&sphere.pos.x, &m.axis[0].x, center);
                mode = func_060238(&sphere.pos.x);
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
