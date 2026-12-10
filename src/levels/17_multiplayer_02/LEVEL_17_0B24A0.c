/* USA LEVEL_17.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0B24A0..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_07A030(int id);
extern int func_0A4590(int value);
extern int func_0AB4E8(void);
extern void func_018518(int a, int b);
extern int func_0A7C38(struct Obj *p, int arg);
extern int func_0A8998(struct vec *p);
extern int func_110358(unsigned int index, unsigned int value);
extern char D_002683F0[];

void func_0CA3B8(void)
{
  unsigned int f = func_07A030(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0A4590(7);
    func_0A4590(0);
    func_018518(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0A4590(7);
    func_0A4590(0);
    if (func_0AB4E8() == 0)
    {
      func_018518(4, 0);
    }
  }
  else
  {
    func_0A7C38((struct Obj *) D_002683F0, (int) f);
  }
  obj = (char *) func_0A8998((struct vec *) D_002683F0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_110358(0, f);
    }
  }
}
