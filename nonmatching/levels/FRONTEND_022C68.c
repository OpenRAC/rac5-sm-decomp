/* USA FRONTEND.REL:0x022C68. Retained C candidate.
 * GCC pinned, GNU EE assembler, -O2 -G0.
 * 712 bytes against the closed 720-byte body, 151 differing words from +0x28.
 * Reopen when the indirect methods and the post-return word have independent owners.
 */
typedef struct lvl_stack {
    int entries[8];
    int depth;
} EntryStack;

typedef struct {
    short adjustment;
    short padding;
    void (*call)(char *object);
} Method;

typedef struct {
    char pad_00[8];
    Method update;
    Method enter;
    Method finish;
    Method process;
} Methods;

typedef struct {
    int type;
    int pad_04;
    int next;
    int action;
    unsigned char state;
    char pad_11[3];
    const Methods *methods;
} Entry;

typedef struct {
    EntryStack stack;
    Entry **entries;
    char pad_28[8];
    int phase;
    int pending;
} State;

extern int func_022A48(int *);
extern int func_022A58(int *);
extern int func_022A68(int *);
extern int func_022A78(int *);
extern int func_022A80(int *);
extern void func_022A88(int *);
extern void func_022A98(char *);
extern int func_022F40(EntryStack *, int);
extern int *func_022FC8(int *);
extern int func_022FE8(int *);

static __inline__ void Call(Entry *entry, const Method *method)
{
    method->call((char *)entry + method->adjustment);
}

void func_022C68(void *state)
{
    State *s = state;
    Entry *entry;
    int current;
    int action;
    int next;

    if (s->stack.depth == 0 || s->phase != 1)
        return;

    current = *func_022FC8(s->stack.entries);
    action = func_022A80(&s->entries[current]->type);
    next = func_022A78(&s->entries[current]->type);
    if (action == 1) {
        if (func_022A58(&s->entries[current]->type)) {
            entry = s->entries[current];
            Call(entry, &entry->methods->finish);
            if (next >= 0) {
                entry = s->entries[next];
                Call(entry, &entry->methods->enter);
                *func_022FC8(s->stack.entries) = next;
            }
        }
    } else if (action == 0) {
        if (func_022A68(&s->entries[current]->type)) {
            entry = s->entries[current];
            Call(entry, &entry->methods->update);
        } else if (func_022A48(&s->entries[current]->type)) {
            entry = s->entries[current];
            Call(entry, &entry->methods->process);
        } else if (func_022A58(&s->entries[current]->type)) {
            entry = s->entries[current];
            Call(entry, &entry->methods->finish);
            s->phase = 3;
        }
    } else if (action == 2) {
        if (!func_022A58(&s->entries[current]->type) &&
            next >= 0 && s->stack.depth != 8) {
            func_022A98((char *)s->entries[current]);
            func_022F40(&s->stack, next);
            entry = s->entries[next];
            Call(entry, &entry->methods->enter);
            s->pending = -1;
        }
    } else if (action == 3) {
        if (func_022A58(&s->entries[current]->type)) {
            entry = s->entries[current];
            Call(entry, &entry->methods->finish);
            func_022A98((char *)s->entries[current]);
            if ((unsigned int)s->stack.depth >= 2) {
                s->pending = current;
                func_022FE8(s->stack.entries);
                current = *func_022FC8(s->stack.entries);
                func_022A88(&s->entries[current]->type);
            }
        }
    }
}
