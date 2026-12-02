/* Placement of the event handler reconstructed in LEVEL_02_0CA3B8.c.
 * USA LEVEL_22.REL entry 0x0B1F58.
 * The default pinned GNU EE route reproduces all 180 bytes here.
 * The control in src/levels/02_rykan_v/LEVEL_02_0CA3B8.c establishes the
 * source form. Review bindings for its dispatch, descriptor and callees
 * before sharing the implementation with other modules.
 */
struct Obj;
struct vec;

extern unsigned int func_079438(int id);
extern int func_0A4570(int value);
extern int func_0AAFD0(void);
extern void func_016E40(int a, int b);
extern int func_0A7B50(struct Obj *p, int arg);
extern int func_0A88B0(struct vec *p);
extern int func_10B540(unsigned int index, unsigned int value);
extern char D_0027ED70[];

void func_0B1F58(void)
{
  unsigned int f = func_079438(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0A4570(7);
    func_0A4570(0);
    func_016E40(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0A4570(7);
    func_0A4570(0);
    if (func_0AAFD0() == 0)
    {
      func_016E40(4, 0);
    }
  }
  else
  {
    func_0A7B50((struct Obj *) D_0027ED70, (int) f);
  }
  obj = (char *) func_0A88B0((struct vec *) D_0027ED70);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_10B540(0, f);
    }
  }
}
