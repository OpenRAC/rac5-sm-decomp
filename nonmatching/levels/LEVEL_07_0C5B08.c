/* USA LEVEL_07.REL at 0x0C5B08, pinned / gnu-ee-trial.
 * Linked 180/180 bytes. Exact in the isolated level-body link.
 * Review the accepted Rykan V menu source and the local selector and menu data bindings together.
 */

struct Obj;
struct vec;

extern unsigned int func_08A0F0(int id);
extern int func_0B8080(int value);
extern int func_0BEB80(void);
extern void func_01AEE8(int a, int b);
extern int func_0BB708(struct Obj *p, int arg);
extern int func_0BC468(struct vec *p);
extern int func_137070(unsigned int index, unsigned int value);
extern struct vec D_0033EAB0;

void func_0C5B08(void)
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
    func_0BB708((struct Obj *) &D_0033EAB0, (int) f);
  }
  obj = (char *) (unsigned int) func_0BC468(&D_0033EAB0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_137070(0, f);
    }
  }
}
