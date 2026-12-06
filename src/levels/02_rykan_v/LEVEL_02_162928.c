typedef struct Rec {
    char pad_00[4];
    int w4;
    int w8;
    int wC;
    int w10;
} Rec;
typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Rec *rec;
} Obj;
extern unsigned int D_0021BD54;

static __inline__ int rebase(unsigned int *entry)
{
    unsigned int value = *entry;
    if (value == 0)
        return 0;
    *entry = D_0021BD54 + value;
    return 1;
}

int func_162928(Obj *o)
{
    Rec *r = o->rec;
    int had;

    o->state = 0;
    had = rebase(&r->w4);
    if (!had)
        return 0;
    if (r->w8 != 0)
        r->w8 = D_0021BD54 + r->w8;
    if (r->wC != 0)
        r->wC = D_0021BD54 + r->wC;
    if (r->w10 != 0)
        r->w10 = D_0021BD54 + r->w10;
    return 1;
}
