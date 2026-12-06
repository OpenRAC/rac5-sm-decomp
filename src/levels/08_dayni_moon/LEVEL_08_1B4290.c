extern int D_00264470;
extern void func_018A68(void);
extern void func_019F80(void);
extern int func_01B220(int entry, int enabled);

void func_1B4290(void *context)
{
    func_018A68();
    func_019F80();
    func_01B220(D_00264470 + 1, 1);
}
