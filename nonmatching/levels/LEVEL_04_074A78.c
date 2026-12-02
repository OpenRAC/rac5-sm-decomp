/* USA LEVEL_04.REL:074A78. Updates emitter positions, phase transitions, and child offsets.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_04.REL:074A78: 944/1032 linked bytes,
 * 256 differing words, first difference +0x0.
 * LEVEL_08.REL:0786E0: 944/1032 linked bytes,
 * 256 differing words, first difference +0x0.
 * LEVEL_24.REL:06C4D8: 944/1032 linked bytes,
 * 256 differing words, first difference +0x0.
 * Reopen when the following can be tested. Find the original phase split and
 * verify the vector lifetimes around the two accepted child helpers.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Child {
    char pad00[0x0c];
    Vec3 pos;
    char pad18[0x20];
    Vec3 *base;
    struct Child *next;
    char pad40[4];
    Vec3 offset;
} Child;

typedef struct Node {
    char pad00[6];
    unsigned char shade;
    char pad07[5];
    Vec3 pos;
    char pad18[8];
    Vec3 anchor;
    char pad2c[4];
    Vec3 *base;
    struct Node *copy;
    float travel;
    Vec3 *axis;
    Child *children;
    char pad44[8];
    Vec3 *origin;
    float rate;
    Vec3 target;
    float clock;
    Vec3 initial;
} Node;

typedef struct {
    char pad00[0x1c];
    Vec3 *anchor;
    char pad20[0x20];
    Node *main;
    char pad44[6];
    unsigned char mode;
} Emitter;

typedef struct {
    char pad00[0x1c];
    unsigned int mode;
    char pad20[4];
    float waitMin, waitMax;
    char pad2c[0x0c];
    unsigned int childCount;
    char pad3c[0x14];
    float timeMin, timeMax;
    char pad58[4];
    unsigned char shadeStep;
} Settings;

extern int rand(void);
extern void func_0752C0(float *, char *, float *);
extern void func_075408(void *, float *, void *, char *);

static __inline__ float RandRange(float low, float high)
{
    float range = high - low;
    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Copy3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void func_074A78(Emitter *emitter, Settings *spec, Node *node)
{
    Child *child;
    unsigned int i = 0;
    int reset = 0;

    if (!node)
        return;
    Copy3(&node->pos, node->base);
    Copy3(&node->copy->pos, &node->pos);
    node->shade += spec->shadeStep;
    node->copy->shade = node->shade;
    if (emitter->mode == spec->mode && node == emitter->main)
        Copy3(&node->anchor, emitter->anchor);

    if (__builtin_fabsf(node->rate) <= 0.00001f) {
        node->clock -= 0.033333335f;
        if (node->clock <= 0.0f)
            node->rate = 0.033333335f / RandRange(spec->timeMin, spec->timeMax);
    } else {
        node->clock += node->rate;
        if (1.0f < node->clock) {
            Copy3(&node->initial, &node->target);
            reset = 1;
            if (node != emitter->main)
                func_0752C0(&node->target.x, (char *)emitter, (float *)spec);
            node->rate = 0.0f;
            node->clock = RandRange(spec->waitMin, spec->waitMax);
        }
    }

    node->pos.x += (node->anchor.x - node->pos.x) * -0.03f;
    node->pos.y += (node->anchor.y - node->pos.y) * -0.03f;
    node->pos.z += (node->anchor.z - node->pos.z) * -0.03f;
    child = node->children;
    while (i < spec->childCount && child) {
        Copy3(&child->pos, child->base);
        if (reset)
            func_075408(&child->pos, &child->offset.x, emitter, (char *)spec);
        ++i;
        child = child->next;
    }

    if (node != emitter->main) {
        float clock = node->clock;
        float travel = node->travel;
        Vec3 *axis = node->axis;
        Vec3 *origin = node->origin;
        node->anchor.x = origin->x + axis->x * travel;
        node->anchor.y = origin->y + axis->y * travel;
        node->anchor.z = origin->z + axis->z * travel;
        node->anchor.x = node->anchor.x + (node->target.x - node->initial.x) * clock + node->initial.x;
        node->anchor.y = node->anchor.y + (node->target.y - node->initial.y) * clock + node->initial.y;
        node->anchor.z = node->anchor.z + (node->target.z - node->initial.z) * clock + node->initial.z;
    }
    Copy3(&node->copy->anchor, &node->anchor);
}
