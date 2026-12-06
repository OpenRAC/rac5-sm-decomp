typedef struct Obj Obj;
struct O07C670;
struct S1E7138;

typedef struct {
    int value;
    Obj *first;
    char *second;
} Requests;

typedef struct {
    char pad00[0x4C];
    Requests requests;
    char sequence[0x5C];
    Obj *tracked;
} Handler;

struct Obj {
    char pad00[0x58];
    Handler *handler;
    char pad5C[8];
    unsigned int flags;
};

extern void func_07FAE8(struct O07C670 *obj, int notify);
extern void func_083F98(char *request);
extern void func_1E7138(struct S1E7138 *sequence);
extern void func_07FC48(char *item);
extern Obj *func_17B010(Obj *reference, int kind);
