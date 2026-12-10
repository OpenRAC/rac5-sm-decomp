/* USA LEVEL_03.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0C3890..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_087E78(int id);
extern int func_0B5E08(int value);
extern int func_0BC908(void);
extern void func_01A590(int a, int b);
extern int func_0B9490(struct Obj *p, int arg);
extern int func_0BA1F0(struct vec *p);
extern int func_132438(unsigned int index, unsigned int value);
extern char D_00344030[];

void func_0CA3B8(void)
{
  unsigned int f = func_087E78(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B5E08(7);
    func_0B5E08(0);
    func_01A590(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B5E08(7);
    func_0B5E08(0);
    if (func_0BC908() == 0)
    {
      func_01A590(4, 0);
    }
  }
  else
  {
    func_0B9490((struct Obj *) D_00344030, (int) f);
  }
  obj = (char *) func_0BA1F0((struct vec *) D_00344030);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_132438(0, f);
    }
  }
}
