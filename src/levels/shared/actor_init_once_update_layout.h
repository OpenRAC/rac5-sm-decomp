typedef struct {
    char pad_00[0x184];
    unsigned char initialized;
} InitState;

typedef struct {
    char pad_00[0x58];
    InitState *state;
} Obj;

extern void func_032EB8(Obj *obj);
extern void func_0338E0(Obj *obj);
