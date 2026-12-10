/* USA LEVEL_23.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0BA848..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_07DEE0(int id);
extern int func_0ACDE8(int value);
extern int func_0B38C0(void);
extern void func_019338(int a, int b);
extern int func_0B0440(struct Obj *p, int arg);
extern int func_0B11A0(struct vec *p);
extern int func_1257E8(unsigned int index, unsigned int value);
extern char D_002FA5F0[];

void func_0CA3B8(void)
{
  unsigned int f = func_07DEE0(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0ACDE8(7);
    func_0ACDE8(0);
    func_019338(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0ACDE8(7);
    func_0ACDE8(0);
    if (func_0B38C0() == 0)
    {
      func_019338(4, 0);
    }
  }
  else
  {
    func_0B0440((struct Obj *) D_002FA5F0, (int) f);
  }
  obj = (char *) func_0B11A0((struct vec *) D_002FA5F0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_1257E8(0, f);
    }
  }
}
