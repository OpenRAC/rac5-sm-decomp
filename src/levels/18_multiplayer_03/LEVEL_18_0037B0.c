typedef struct {
    char pad[0x2C0];
    float f_2C0;
    float f_2C4;
} Obj;

typedef struct {
    Obj *p;
} Holder;

extern Holder D_0019C15C;

void func_0037B0(float a, float b)
{
    D_0019C15C.p->f_2C0 = a;
    D_0019C15C.p->f_2C4 = b;
}
