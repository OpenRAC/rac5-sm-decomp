/* USA LEVEL_01.REL:0x0C3AA8, 180-byte body.
 * Isolated pinned / gnu-ee-trial, -O2 -G0.
 * 180 of 180 bytes exact. Adapted from the accepted LEVEL_02:0x0CA3B8 C
 * with local call and data addresses.
 * Reopen: Review the remaining placement bindings and the indexed lookup
 * result as an EE pointer carrier.
 */
/* LEVEL_02:0x0C3AA8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_088020(int id);
extern int func_0B6020(int value);
extern int func_0BCB20(void);
extern void func_01A828(int a, int b);
extern int func_0B96A8(struct Obj *p, int arg);
extern int func_0BA408(struct vec *p);
extern int func_134070(unsigned int index, unsigned int value);
extern char D_003291B0[];

void func_0C3AA8(void)
{
  unsigned int f = func_088020(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B6020(7);
    func_0B6020(0);
    func_01A828(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B6020(7);
    func_0B6020(0);
    if (func_0BCB20() == 0)
    {
      func_01A828(4, 0);
    }
  }
  else
  {
    func_0B96A8((struct Obj *) D_003291B0, (int) f);
  }
  obj = (char *) func_0BA408((struct vec *) D_003291B0);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_134070(0, f);
    }
  }
}
