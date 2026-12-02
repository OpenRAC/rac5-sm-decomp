/* USA LEVEL_10.REL 0x174240. 308-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 348 linked bytes, 81 differing words, first differing word +0xC.
 * The attachment setup assumes the scene supplies the keyed entry. Establish
 * that producer invariant and recover the lookup and controller write
 * lifetimes.
 */

typedef struct {
    char pad_00[0x0C];
    int asset;
    char pad_10[0x14];
    unsigned int key;
    char pad_28[0x1C];
} Entry;

typedef struct {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Scene;

typedef struct Obj Obj;
typedef struct {
    char pad_00[0x100];
    unsigned short first, second;
    char pad_104[0x868];
    float f96C, f970;
    char pad_974[0x460];
    void *table;
} Child;

typedef struct {
    Obj *owner;
    Child *child;
} Controller;

typedef struct {
    char pad_00[0x50];
    Controller controller;
    char pad_58[0x1C8];
    Obj *partner;
    unsigned short saved;
} State;

struct Obj {
    char pad_00[0x58];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0xC];
    unsigned short mode;
    char pad_76[2];
    unsigned int state_flags;
};

extern Scene *D_0020F9F0;
extern int D_0021060C;
extern char D_0022A5F0[];
extern void func_07D188(Obj *, float, unsigned int);
extern void func_172ED8(Controller *);
extern void func_1733D0(char *);
extern void func_174188(Controller *);

void func_174240(Obj *o, Obj *partner)
{
    Scene *scene = D_0020F9F0;
    Entry *entry = 0;
    State *state;
    Controller *controller;
    Child *child;
    unsigned int i;

    for (i = 0; i < scene->count; ++i) {
        if (scene->entries[i].key == 0x60B1D326U) {
            entry = scene->entries + i;
            break;
        }
    }
    /* The caller must supply a scene that has the requested entry. */
    D_0021060C = entry->asset;
    state = o->state;
    controller = &state->controller;
    state->partner = partner;
    state->saved = partner->mode;
    partner->mode = 0;
    child = controller->child;
    controller->owner = o;
    o->flags &= ~0x20U;
    controller->owner->state_flags = (controller->owner->state_flags & 0xFFF0FFFFU) | 0x20000U;
    child->f970 = 100.0f;
    child->first = 57;
    child->table = D_0022A5F0;
    child->second = 57;
    child->f96C = 100.0f;
    func_07D188(partner, 0.0f, 0x60);
    partner->flags &= ~0x20U;
    func_172ED8(controller);
    func_1733D0((char *)controller);
    func_174188(controller);
}
