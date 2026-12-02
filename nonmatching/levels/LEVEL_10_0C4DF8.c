/* LEVEL_10.REL:0x0C4DF8.
 * The pinned route links all 180 body bytes here.
 * Placement binding of LEVEL_02_0CA3B8.c, including the same flags and indexed value.
 * Reopen for reviewed placement-local bindings and the complete module gate.
 */
struct Obj;
struct vec;

extern unsigned int func_088388(int id);
extern int func_0B71F8(int value);
extern int func_0BDE70(void);
extern void func_019EA8(int a, int b);
extern int func_0BA9F0(struct Obj *p, int arg);
extern int func_0BB750(struct vec *p);
extern int func_131EF0(unsigned int index, unsigned int value);
extern char D_003325B0[];

void func_0C4DF8(void)
{
  unsigned int f = func_088388(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B71F8(7);
    func_0B71F8(0);
    func_019EA8(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B71F8(7);
    func_0B71F8(0);
    if (func_0BDE70() == 0)
    {
      func_019EA8(4, 0);
    }
  }
  else
  {
    func_0BA9F0((struct Obj *) D_003325B0, (int) f);
  }
  obj = (char *) func_0BB750((struct vec *) D_003325B0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_131EF0(0, f);
    }
  }
}
