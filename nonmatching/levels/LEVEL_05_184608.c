/* USA LEVEL_05 0x184608, pinned / gnu-ee-trial, -O2 -G0.
 * One differing word at +0xCC in the effect table address addition.
 * Resume when the wrapper contract and the table-index expression are reconciled. */

typedef struct Obj Obj;
typedef struct Context Context;
typedef struct Shape Shape;
typedef struct Box Box;

typedef struct {
    unsigned char count;
    char pad01[3];
    Shape *shapes;
} ShapeList;

typedef struct {
    char pad00[0x10];
    ShapeList *list;
    Box *box;
    char pad18[0x1C];
} Entry;

typedef struct {
    char pad00[4];
    Entry *entries;
} Table;

struct Context {
    char pad00[0x40];
    Table *table;
    unsigned char index;
};

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} FlagObj;

typedef struct {
    char pad00[0x4C];
    FlagObj *flag_obj;
} State;

struct Obj {
    char pad00[0x20];
    float axis[4];
    float position[3];
    char pad3C[0x1C];
    State *state;
};

extern Context *D_2213DC;
extern char D_208D00[];
extern int D_2096F0;
extern void func_121920(float *out, const Obj *matrix, const float *local);
extern int func_01E7A0(float radius, float *position, Shape *shapes, int count, const float *matrix);
extern int func_10FA58(float radius, float *position, Box *box, const float *matrix);
extern int func_0270A8(void);
extern int func_039890(float duration, int effect, int mode, float *position, float *axis, Obj *obj);

void func_184608(Obj *obj, const float *source, float radius)
{
    float position[3];
    Context *context;
    Entry *entry;
    unsigned char hit;

    func_121920(position, obj, source + 9);
    context = D_2213DC;
    entry = &context->table->entries[context->index];
    if (entry->list)
        hit = func_01E7A0(radius, position, entry->list->shapes, entry->list->count, (const float *)context);
    else
        hit = func_10FA58(radius, position, entry->box, (const float *)context);

    if (hit) {
        const char *table = D_208D00;
        State *state = obj->state;
        int offset = func_0270A8() * 16 + 8;
        table += offset + (D_2096F0 - 1) * 64;
        func_039890(*(const float *)(table + 0x20), 0, 3, obj->position, obj->axis, obj);
        state->flag_obj->flags |= 0x200000U;
    }
}
