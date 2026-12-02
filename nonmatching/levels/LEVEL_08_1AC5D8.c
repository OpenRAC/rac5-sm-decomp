/* USA LEVEL_08.REL 0x1AC5D8, 408-byte candidate.
 * pinned/gnu-ee-trial at -O2 -G0 linked 420 bytes with
 * 99 differing words, first at +0x8. The named import site is displaced.
 * Recover the initial guard structure and node registration field types that preserve the callback's stack and rand placement.
 */
typedef struct Door Door;

typedef struct {
    char pad00[0xC];
    unsigned int w0C, w10, w14;
    char pad18[0x1C];
} Model;

typedef struct {
    char pad00[4];
    Model *models;
    char pad08[0x37];
    unsigned char option;
} Models;

typedef struct {
    void *a;
    void *b;
    Door *trigger;
} Config;

typedef struct {
    void *next;
    char pad04[0xA];
    unsigned char mode;
    unsigned char far;
    Door *door;
    void *prev;
    void *link;
    float v1, v2, v3;
    char pad28[4];
    unsigned char flip;
} Node;

struct Door {
    char pad00[0x40];
    Models *models;
    unsigned char modelIndex;
    char pad45[0xF];
    Config *config;
    Node *node;
    char pad5C[0x8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char b76, b77;
};

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char opaque[0x68];
} Entry;

extern Entry D_0027E978[];
extern int rand(void);
extern int func_089D30(void *a, void *b, void *entity);
extern void func_09D490(Entry *entry, Node *node, Vec4 *a, Vec4 *b, unsigned int flags);

int func_1AC5D8(Door *o)
{
    Config *config;
    Node *node;
    Model *model;
    unsigned int bits;
    Vec4 a, b;
    unsigned int far;

    o->b77 = 80;
    config = o->config;
    o->b76 = 80;
    node = o->node;
    if (config->a == 0 || config->b == 0 || config->trigger == 0
        || (config->trigger->flags & 1) == 0)
        return 0;

    node->v1 = 0.0f;
    node->v2 = 0.0f;
    node->v3 = 7.75f;
    node->flip = (rand() >> 30) != 0;
    node->door = o;
    node->mode = 2;
    node->link = 0;
    node->prev = 0;
    node->next = 0;

    model = &o->models->models[o->modelIndex];
    bits = (o->flags & 0x1420) | 1;
    if (model->w0C != 0)
        bits |= 0x80;
    if (model->w10 != 0)
        bits |= 0x100;
    if (model->w14 != 0)
        bits |= 0x200;
    if (o->models->option == 1)
        bits |= 0x800;
    if (o->flags & 8)
        bits |= 0x400;

    if (func_089D30(&a, &b, o)) {
        far = b.x - a.x > 8.0f || b.z - a.z > 8.0f;
        node->far = far;
        func_09D490(&D_0027E978[far], node, &a, &b, bits);
    }
    return 1;
}
