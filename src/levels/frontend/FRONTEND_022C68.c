/* FRONTEND:0x022C68, 720 bytes. Entry-stack update: runs the current entry's action (update/process/finish, finish-and-enter-next, push next, finish-and-pop) through its method table. */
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

static __inline__ int StackNotFull(EntryStack *st) { return st->depth != 8; }
void func_022C68(void *state)
{
    State *s = state;
    int current;
    int action;
    int next;

    if (s->stack.depth == 0 || s->phase != 1)
        return;

    current = *func_022FC8(s->stack.entries);
    action = func_022A80(&s->entries[current]->type);
    next = func_022A78(&s->entries[current]->type);
    switch ((unsigned int)action) {
    case 0:
        if (func_022A68(&s->entries[current]->type)) {
            { Entry *e = s->entries[current]; Call(e, &e->methods->update); }
        } else if (func_022A48(&s->entries[current]->type)) {
            { Entry *e = s->entries[current]; Call(e, &e->methods->process); }
        } else if (func_022A58(&s->entries[current]->type)) {
            { Entry *e = s->entries[current]; Call(e, &e->methods->finish); }
            s->phase = 3;
        }
        break;
    case 1:
        if (func_022A58(&s->entries[current]->type)) {
            { Entry *e = s->entries[current]; Call(e, &e->methods->finish); }
            if (next >= 0) {
                { Entry *e = s->entries[next]; Call(e, &e->methods->enter); }
                *func_022FC8(s->stack.entries) = next;
            }
        }
        break;
    case 2:
        if (!func_022A58(&s->entries[current]->type) &&
            next >= 0 && StackNotFull(&s->stack)) {
            func_022A98((char *)s->entries[current]);
            func_022F40(&s->stack, next);
            { Entry *e = s->entries[next]; Call(e, &e->methods->enter); }
            s->pending = -1;
        }
        break;
    case 3:
        if (func_022A58(&s->entries[current]->type)) {
            { Entry *e = s->entries[current]; Call(e, &e->methods->finish); }
            func_022A98((char *)s->entries[current]);
            if ((unsigned int)s->stack.depth >= 2) {
                s->pending = current;
                func_022FE8(s->stack.entries);
            }
            current = *func_022FC8(s->stack.entries);
            func_022A88(&s->entries[current]->type);
        }
        break;
    }
}
