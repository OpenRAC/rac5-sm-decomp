/* USA LEVEL_09.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0C0D58..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_0849D8(int id);
extern int func_0B32D0(int value);
extern int func_0B9DD0(void);
extern void func_019C18(int a, int b);
extern int func_0B6958(struct Obj *p, int arg);
extern int func_0B76B8(struct vec *p);
extern int func_12D008(unsigned int index, unsigned int value);
extern char D_00310930[];

void func_0CA3B8(void)
{
  unsigned int f = func_0849D8(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B32D0(7);
    func_0B32D0(0);
    func_019C18(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B32D0(7);
    func_0B32D0(0);
    if (func_0B9DD0() == 0)
    {
      func_019C18(4, 0);
    }
  }
  else
  {
    func_0B6958((struct Obj *) D_00310930, (int) f);
  }
  obj = (char *) func_0B76B8((struct vec *) D_00310930);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_12D008(0, f);
    }
  }
}
