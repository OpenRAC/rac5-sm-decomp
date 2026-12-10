/* USA LEVEL_16.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0B2F60..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_0795B8(int id);
extern int func_0A50B0(int value);
extern int func_0ABFA8(void);
extern void func_018B98(int a, int b);
extern int func_0A86F8(struct Obj *p, int arg);
extern int func_0A9458(struct vec *p);
extern int func_110DE0(unsigned int index, unsigned int value);
extern char D_002770F0[];

void func_0CA3B8(void)
{
  unsigned int f = func_0795B8(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0A50B0(7);
    func_0A50B0(0);
    func_018B98(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0A50B0(7);
    func_0A50B0(0);
    if (func_0ABFA8() == 0)
    {
      func_018B98(4, 0);
    }
  }
  else
  {
    func_0A86F8((struct Obj *) D_002770F0, (int) f);
  }
  obj = (char *) func_0A9458((struct vec *) D_002770F0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_110DE0(0, f);
    }
  }
}
