typedef struct Sub {
    char pad00[0x10C];
    unsigned char f10C;
    char pad10D[0x154 - 0x10D];
    int f154;
    char pad158[0x164 - 0x158];
    unsigned char f164;
} Sub;

typedef struct Obj {
    char pad00[0x46];
    unsigned char f46;
    char pad47[0x58 - 0x47];
    Sub *sub;
} Obj;

extern const float D_00244298;

extern void *func_177868(Obj *o);
extern int func_1771A8(Obj *o);
extern void func_1DDCF8(Obj *o);
extern void func_07FAE8(Obj *o, int a);
extern void func_080188(Obj *o, int a, int b, int c, float x, float y);

void func_176918(Obj *o, unsigned char mode)
{
    Sub *s;
    int r;

    s = o->sub;
    func_177868(o);
    s->f164 = 0;
    switch (mode) {
    case 0:
    case 4:
        if (s->f10C) {
            s->f10C = 0;
            func_080188(o, 0, 0, 1, D_00244298, 0.0f);
        }
        break;
    case 1:
        r = func_1771A8(o);
        s->f154 = r;
        if (r == 0) {
            func_07FAE8(o, 1);
            return;
        }
        func_1DDCF8(o);
        break;
    case 2:
        func_1DDCF8(o);
        break;
    case 3:
    default:
        break;
    }
    o->f46 = mode;
}
