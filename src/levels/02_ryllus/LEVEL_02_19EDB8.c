/* USA LEVEL_02.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_18BBD8.c
   (LEVEL_01.REL 0x18BBD8, matched in PR #477), placed at 0x19EDB8. Calls and data
   use this module's local addresses. */
typedef struct Fx {
    char pad0[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Fx;

typedef struct Rec {
    float f0;
    Fx *off;
    Fx *on;
    float vec[3];
} Rec;

typedef struct Obj {
    char pad0[0x45];
    unsigned char state;
    unsigned char flag;
    char pad1[0x58 - 0x47];
    Rec *rec;
} Obj;

extern void func_0872A0(Obj *o, Fx *fx, float *vec, int a, int b, int c, int d, int e, float x, float y, float z, float w);

void func_18BBD8(Obj *o, int want)
{
    Rec *r;
    Fx *fx;
    float *vec;
    float *v4;
    int cur;

    cur = o->flag != 0;
    r = o->rec;
    if (want == cur) {
        switch (o->state) {
        case 4:
            o->flag = o->flag == 0;
            if (o->flag == 0) {
                fx = r->off;
            } else {
                fx = r->on;
            }
            v4 = r->vec;
            if (fx != 0) {
                func_0872A0(o, fx, v4, 1, 0, 1, 0, 1, fx->f14, fx->f18, fx->f1C, fx->f20);
            }
            o->state = 1;
            break;
        case 1:
        case 3:
            o->state = 2;
            break;
        default:
            break;
        }
    } else {
        switch (o->state) {
        case 2:
            o->state = 1;
            break;
        case 0:
            vec = r->vec;
            r->f0 = 1.0f;
            fx = r->off;
            if (fx != 0) {
                func_0872A0(o, fx, vec, 1, 0, 1, 0, 1, fx->f14, fx->f18, fx->f1C, fx->f20);
            }
            o->state = 3;
            break;
        default:
            break;
        }
    }
}
