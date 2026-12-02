/* USA LEVEL_16.REL at 0x147E98. Finds a free reaction slot or releases the last replaceable one, then dispatches the class callback.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 348 of 368 bytes with 72 differing words. First difference at +0x4.
 * Recover the handle-scan inline and reconcile its handler declaration with the other callback call sites.
 */

typedef struct Item Item;
typedef struct Owner Owner;

typedef int (*Handler)(Item *item, int a, int b, const float *pos,
                       const float *dir, Owner *owner, float scale);

typedef struct {
    unsigned char pad[0x20];
    Handler react;
} Class;

struct Item {
    unsigned char pad[0x40];
    Class *type;
};

typedef struct {
    unsigned char pad[4];
    unsigned int handles[2];
    unsigned char pad0c[0x14];
    unsigned int request;
} State;

struct Owner {
    unsigned char pad[0x20];
    float dir[4];
    float pos[4];
    unsigned char pad40[0x18];
    State *state;
};

typedef struct {
    unsigned char pad[0x68];
    int kind;
} Record;

typedef struct {
    int mode;
    float scale;
    int a;
    int b;
} Request;

extern Request D_001CDC28[];
extern float D_001E0630;
extern int func_147E20(int item);
extern Record *func_147E60(unsigned int handle);
extern void func_147DD0(unsigned int handle);
extern int func_147BB0(int pos, int item);

void func_147E98(Owner *owner, Item *item)
{
    State *state;
    int free_slot = -1;
    int replaceable = -1;
    int i;
    Record *record;
    Request *request;
    Handler handler;
    float scale;

    if (!item || !item->type->react)
        return;
    state = owner->state;
    if (func_147E20((int)item))
        return;

    for (i = 0; i < 2; ++i) {
        record = func_147E60(state->handles[i]);
        if (!record) {
            free_slot = i;
            break;
        }
        if (record->kind == 2)
            replaceable = i;
    }
    if (free_slot < 0 && replaceable >= 0) {
        free_slot = replaceable;
        func_147DD0(state->handles[free_slot]);
    }
    if (free_slot < 0)
        return;

    state->handles[free_slot] = func_147BB0((int)owner->pos, (int)item);
    handler = item->type->react;
    if (handler) {
        request = &D_001CDC28[state->request];
        scale = request->scale;
        if (request->mode > 0 && request->mode < 3)
            scale = D_001E0630 * scale;
        handler(item, request->a, request->b, owner->pos, owner->dir, owner, scale);
    }
}
