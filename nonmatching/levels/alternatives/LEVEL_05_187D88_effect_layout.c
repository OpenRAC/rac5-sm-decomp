/* USA LEVEL_05 0x187D88, pinned / gnu-ee-trial, -O2 -G0.
 * 212/220 linked bytes, 41 differing words starting at +0x34.
 * This form expresses the 64-byte records and 16-byte rows as an array.
 * Retry if the original table expression or a typed accessor is recovered. */

typedef struct {
    char pad00[0x20];
    float pos20[3];
    char pad2C[4];
    float pos30[3];
    char pad3C[9];
    unsigned char state_45;
    char pad45[0x12];
    char *rec_58;
    char pad5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad00[0x38];
    char *link_38;
    char pad3C[0xC];
    signed char seen_48;
} Rec;

typedef struct {
    float value[3];
    float unused;
} EffectVariant;

typedef struct {
    EffectVariant primary[2];
    EffectVariant secondary[2];
} EffectRecord;

extern EffectRecord D_00208D00[];
extern int D_002096F0;

extern int func_0270A8(void);
extern int func_039890(float f, int a, int b, float *p, float *q, Obj *o);
extern void func_079CF8(char *a0, int a1);
extern void func_1865E8(Obj *o, int a1);

void func_187D88(Obj *o)
{
    EffectRecord *base;
    Rec *r;
    int idx;

    base = D_00208D00;
    r = (Rec *)o->rec_58;
    idx = func_0270A8();
    func_039890(base[D_002096F0 - 1].secondary[idx].value[2], 9, 3, o->pos30, o->pos20, o);
    o->flags_64 |= 0x200000;
    if (r->seen_48 == 0) {
        if (o->state_45 == 7 || o->state_45 == 9) {
            if (r->link_38 != 0) {
                func_079CF8(r->link_38, 1);
                r->link_38 = 0;
            }
        }
        r->seen_48 = o->state_45;
        func_1865E8(o, 5);
    }
}
