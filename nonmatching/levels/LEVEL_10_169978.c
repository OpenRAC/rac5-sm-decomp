/* USA LEVEL_10.REL 0x169978. 224-byte body.
 * pinned/gnu-ee-trial, -quiet -O2 -G0.
 * 260 linked bytes, 60 differing words, first differing word +0x4.
 * The keyed initializer can reject the spawned entity and clear the stored
 * result. Reconcile the entity pointer result with the accepted caller and
 * recover the sentinel loop lifetimes.
 */

typedef struct Item Item;
typedef struct Entity Entity;

struct Entity {
    char pad_00[0x64];
    unsigned int flags;
};

typedef struct {
    char pad_00[8];
    Entity *entity;
} ItemState;

struct Item {
    char pad_00[0x58];
    ItemState *state;
};

typedef struct {
    char pad_00[0x24];
    unsigned int key;
} Class;

typedef struct {
    char pad_00[0x40];
    Class *cls;
} Template;

typedef struct {
    unsigned int key;
    int (*init)(Entity *entity);
    unsigned char kind;
    char pad_09[3];
} Entry;

extern Entry D_00229638[];
extern Entity *func_169A58(Template *src, int context, int kind);
extern void func_07CCA0(Entity *entity, int notify);
extern void func_169818(Item *item, unsigned char state);

Entity *func_169978(Item *item, Template *src)
{
    unsigned int key = src->cls->key;
    ItemState *state = item->state;
    unsigned int i = 0;
    int kind = 0;
    int (*init)(Entity *) = 0;
    Entity *entity;

    while (D_00229638[i].key != 0) {
        if (D_00229638[i].key == key) {
            kind = D_00229638[i].kind;
            init = D_00229638[i].init;
            break;
        }
        ++i;
    }
    entity = func_169A58(src, (int)item, kind);
    state->entity = entity;
    if (entity != 0) {
        if (init != 0 && !init(entity)) {
            func_07CCA0(state->entity, 1);
            state->entity = 0;
            return 0;
        }
        state->entity->flags |= 0x10;
        func_169818(item, 1);
        return state->entity;
    }
    return 0;
}
