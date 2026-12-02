/*
 * GrindrailGate pool-release callback. Same pool-release body as the accepted
 * LEVEL_03_179DC8 placement, with the local entry name from this descriptor.
 * The pinned GNU EE object links exactly across seven modules with reviewed
 * pool and release-function bindings. It still needs placement integration.
 */
typedef struct {
    char pad60[0x60];
    void *entries;
    void *nodes;
} Obj;

typedef struct {
    unsigned short handle;
    char pad_02;
    unsigned char pool;
} Slot;

typedef struct {
    char pad_00[0x58];
    Slot *slot;
} Owner;

extern Obj D_0024A578[];
extern void func_095488(Obj *o, unsigned int index);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095488(pool, *h);
        *h = 0xFFFF;
    }
}

void func_1792D0(Owner *o)
{
    Slot *slot = o->slot;

    Release(&D_0024A578[slot->pool], &slot->handle);
}
