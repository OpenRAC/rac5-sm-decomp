/* LEVEL_24:0x0C0BE0 -- placement copy of LEVEL_01_0C7318.c: prepares the object, clears its field at +0x18, forwards three cached words to the first helper and starts the 0xA handler. */
extern int D_001D1898;
extern int D_001D189C;
extern int D_001D18A0;

struct Obj;
typedef struct Obj2 {
    char pad00[0x18];
    int f18;
} Obj2;

extern void func_12B178(struct Obj *p);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int value);

void func_0C0BE0(Obj2 *o)
{
    int *p = &o->f18;

    func_12B178((struct Obj *)o);
    *p = 0;
    func_0D08A8(3, (const char *)D_001D1898, (const char *)D_001D189C, (const char *)D_001D18A0);
    func_0D08E0(0xA);
}
