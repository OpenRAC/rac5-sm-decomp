/* LEVEL_15:0x111698. Classifies the scene batch and submits its visible records. */
typedef struct { float x, y, z; } Vec3;
typedef struct { float f[12]; } Matrix;
typedef struct { Vec3 normal; float offset; } Plane;

typedef struct {
    char pad_00[0x60];
    Plane planes[5];
} Frustum;

typedef struct Item Item;

struct Item {
    Item *next;
    char pad_04[0xD8];
    Matrix matrix;
    unsigned char pad_10C;
    unsigned char classification;
    char pad_10E[0x136];
    float bounds;
};

typedef struct Node Node;
struct Node {
    Node *next;
    char pad_04[8];
    Item *sentinel;
};

typedef struct {
    char pad_00[8];
    Node *nodes;
    char pad_0C[0x10];
    int payload[6];
    char render_state[0x2C];
    float scale;
} Actor;

typedef struct {
    char payload[0x90];
} Record;

typedef struct {
    char pad_00[0x1A9C];
    Record *next;
    Record *limit;
} RecordAllocator;

extern RecordAllocator D_0017B278;
extern int *D_0015B710;
extern Frustum *D_0014ADC0;
extern float sqrtf(float);
extern int func_060200(const Vec3 *center, float radius);
extern void func_0ECD00(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern void func_029CF8(Record *out, void *state, Matrix *transform, float *position,
                       int style, int classification, float inverse_length);
extern void func_02AC00(int pass, int records, int count, char *state,
                       int *payload, int slot, int flags);

void func_111698(Actor *actor)
{
    Record *first = D_0017B278.next;
    Record *cursor = first;
    Record *limit = first + (D_0017B278.limit - first);
    int style = *D_0015B710;
    float scale = actor->scale;
    Node *node;
    int count;

    if (cursor >= limit)
        return;

    for (node = actor->nodes; node != 0; node = node->next) {
        Item *item;
        for (item = node->sentinel->next; item != 0; item = item->next) {
            const Vec3 *center = (const Vec3 *)(item->matrix.f + 9);
            float radius = item->bounds * 2.5f;
            float outer = item->bounds * 10.0f;
            Plane *plane = D_0014ADC0->planes;
            Plane *end = plane + 5;
            unsigned int mask = 3;

            for (; plane != end; ++plane) {
                float distance = center->x * plane->normal.x + center->y * plane->normal.y +
                                 center->z * plane->normal.z + plane->offset;
                if (distance < -outer) {
                    mask = 0;
                    break;
                }
                if (distance < -radius)
                    mask &= ~1u;
            }

            item->classification = mask;
            if (mask & 1) {
                Matrix transform;
                float inverse;
                int classification;
                func_0ECD00(&transform, 0, &item->matrix, scale, scale, scale);
                inverse = 1.0f / sqrtf(transform.f[6] * transform.f[6] +
                                       transform.f[7] * transform.f[7] +
                                       transform.f[8] * transform.f[8]);
                classification = func_060200(center, radius);
                func_029CF8(cursor, actor->render_state, &transform, transform.f + 9,
                            style, classification, inverse);
                ++cursor;
                if (cursor == limit)
                    break;
            }
        }
    }
    count = cursor - first;
    D_0017B278.next += count;
    if (count > 0)
        func_02AC00(0, (int)first, count, actor->render_state, actor->payload, 0, 0);
}

/* pinned, 2 linked USA placements. 740/704 bytes, 185 differing words, first difference +0x0.
 * Reopen when the following evidence is available.
 * Reconcile the return and payload contract of 060200 with the coordinator before changing the shared declaration or scheduling the inner group loop.
 */
