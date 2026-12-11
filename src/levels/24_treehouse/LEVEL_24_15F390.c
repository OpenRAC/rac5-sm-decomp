/* USA LEVEL_24.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_19F960.c
   (LEVEL_01.REL 0x19F960), placed at 0x15F390..+92. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x19F960 -- gives back the pool entry held by the attached slot and marks the slot as empty. */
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

extern Obj D_001FB5F8[];
extern void func_08E658(Obj *o, unsigned int index);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_08E658(pool, *h);
        *h = 0xFFFF;
    }
}

void func_19F960(Owner *o)
{
    Slot *slot = o->slot;

    Release(&D_001FB5F8[slot->pool], &slot->handle);
}
