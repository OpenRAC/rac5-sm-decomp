/* Placement of the event handler reconstructed in LEVEL_02_0CA3B8.c.
 * USA LEVEL_21.REL entry 0x0A40F0.
 * The default pinned GNU EE route reproduces all 180 bytes here.
 * The control in src/levels/02_rykan_v/LEVEL_02_0CA3B8.c establishes the
 * source form. Review bindings for its dispatch, descriptor and callees
 * before sharing the implementation with other modules.
 */
struct Obj;
struct vec;

extern unsigned int func_06C700(int id);
extern int func_096530(int value);
extern int func_09D168(void);
extern void func_016A10(int a, int b);
extern int func_099CF0(struct Obj *p, int arg);
extern int func_09AA50(struct vec *p);
extern int func_0F2F38(unsigned int index, unsigned int value);
extern char D_002409F0[];

void func_0A40F0(void)
{
  unsigned int f = func_06C700(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_096530(7);
    func_096530(0);
    func_016A10(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_096530(7);
    func_096530(0);
    if (func_09D168() == 0)
    {
      func_016A10(4, 0);
    }
  }
  else
  {
    func_099CF0((struct Obj *) D_002409F0, (int) f);
  }
  obj = (char *) func_09AA50((struct vec *) D_002409F0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_0F2F38(0, f);
    }
  }
}
