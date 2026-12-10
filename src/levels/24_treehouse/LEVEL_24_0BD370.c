/* USA LEVEL_24.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0BD370..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_0812C0(int id);
extern int func_0AF8B0(int value);
extern int func_0B63E8(void);
extern void func_018E18(int a, int b);
extern int func_0B2F38(struct Obj *p, int arg);
extern int func_0B3C98(struct vec *p);
extern int func_129B70(unsigned int index, unsigned int value);
extern char D_002F5070[];

void func_0CA3B8(void)
{
  unsigned int f = func_0812C0(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0AF8B0(7);
    func_0AF8B0(0);
    func_018E18(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0AF8B0(7);
    func_0AF8B0(0);
    if (func_0B63E8() == 0)
    {
      func_018E18(4, 0);
    }
  }
  else
  {
    func_0B2F38((struct Obj *) D_002F5070, (int) f);
  }
  obj = (char *) func_0B3C98((struct vec *) D_002F5070);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_129B70(0, f);
    }
  }
}
