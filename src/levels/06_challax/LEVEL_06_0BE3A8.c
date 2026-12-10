/* USA LEVEL_06.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0BE3A8..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_080E98(int id);
extern int func_0B0848(int value);
extern int func_0B7420(void);
extern void func_019028(int a, int b);
extern int func_0B3FA8(struct Obj *p, int arg);
extern int func_0B4D08(struct vec *p);
extern int func_12A740(unsigned int index, unsigned int value);
extern char D_00315F30[];

void func_0CA3B8(void)
{
  unsigned int f = func_080E98(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B0848(7);
    func_0B0848(0);
    func_019028(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B0848(7);
    func_0B0848(0);
    if (func_0B7420() == 0)
    {
      func_019028(4, 0);
    }
  }
  else
  {
    func_0B3FA8((struct Obj *) D_00315F30, (int) f);
  }
  obj = (char *) func_0B4D08((struct vec *) D_00315F30);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_12A740(0, f);
    }
  }
}
