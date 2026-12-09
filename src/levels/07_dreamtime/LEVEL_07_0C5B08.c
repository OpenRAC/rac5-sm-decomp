/* USA LEVEL_07.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0C5B08..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_08A0F0(int id);
extern int func_0B8080(int value);
extern int func_0BEB80(void);
extern void func_01AEE8(int a, int b);
extern int func_0BB708(struct Obj *p, int arg);
extern int func_0BC468(struct vec *p);
extern int func_137070(unsigned int index, unsigned int value);
extern char D_0033EAB0[];

void func_0CA3B8(void)
{
  unsigned int f = func_08A0F0(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B8080(7);
    func_0B8080(0);
    func_01AEE8(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B8080(7);
    func_0B8080(0);
    if (func_0BEB80() == 0)
    {
      func_01AEE8(4, 0);
    }
  }
  else
  {
    func_0BB708((struct Obj *) D_0033EAB0, (int) f);
  }
  obj = (char *) func_0BC468((struct vec *) D_0033EAB0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_137070(0, f);
    }
  }
}
