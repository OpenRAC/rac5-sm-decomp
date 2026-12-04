/* LEVEL_07:0x0C9378 -- placement copy of LEVEL_24_0C0BE0.c: placement copy of LEVEL_01_0C7318.c: prepares the object, clears its field at +0x18, forwards three cached words to the first helper and starts the 0xA handler. */
extern int D_00214F18;
extern int D_00214F1C;
extern int D_00214F20;

struct Obj;
typedef struct Obj2 {
    char pad00[0x18];
    int f18;
} Obj2;

extern void func_138678(struct Obj *p);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D8FE8(int value);

void func_0C9378(Obj2 *o)
{
    int *p = &o->f18;

    func_138678((struct Obj *)o);
    *p = 0;
    func_0D8FB0(3, (const char *)D_00214F18, (const char *)D_00214F1C, (const char *)D_00214F20);
    func_0D8FE8(0xA);
}
