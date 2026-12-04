/* LEVEL_19.REL:0x0B2838, 180-byte body.
 * Uses the accepted LEVEL_02:0x0CA3B8 menu handler with the original placement-local call and data addresses.
 * The isolated pinned link is byte-exact at this placement.
 * Qualify the placement-specific call bindings and the menu state address before reusing the accepted source.
 */
struct Obj;
struct vec;

extern unsigned int func_079AA0(int id);
extern int func_0A4928(int value);
extern int func_0AB880(void);
extern void func_018898(int a, int b);
extern int func_0A7FD0(struct Obj *p, int arg);
extern int func_0A8D30(struct vec *p);
extern int func_111480(unsigned int index, unsigned int value);
extern char D_00277270[];

void func_0B2838(void)
{
  unsigned int f = func_079AA0(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0A4928(7);
    func_0A4928(0);
    func_018898(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0A4928(7);
    func_0A4928(0);
    if (func_0AB880() == 0)
    {
      func_018898(4, 0);
    }
  }
  else
  {
    func_0A7FD0((struct Obj *) D_00277270, (int) f);
  }
  obj = (char *) func_0A8D30((struct vec *) D_00277270);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_111480(0, f);
    }
  }
}
