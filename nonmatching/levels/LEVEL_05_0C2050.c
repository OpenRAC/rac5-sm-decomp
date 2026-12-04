/* LEVEL_05.REL 0x0C2050, 180-byte body.
 * Placement of the accepted LEVEL_02_0CA3B8 source. The calls and state-record address use the Medical Outpost bindings.
 * The pinned route links all 180 retail bytes at this placement.
 * Reuse the accepted source through per-placement code and data bindings.
 */
/* LEVEL_05:0x0C2050 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_085978(int id);
extern int func_0B45C8(int value);
extern int func_0BB0C8(void);
extern void func_019DC0(int a, int b);
extern int func_0B7C50(struct Obj *p, int arg);
extern int func_0B89B0(struct vec *p);
extern int func_12F9E8(unsigned int index, unsigned int value);
extern char D_00315070[];

void func_0C2050(void)
{
  unsigned int f = func_085978(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0B45C8(7);
    func_0B45C8(0);
    func_019DC0(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0B45C8(7);
    func_0B45C8(0);
    if (func_0BB0C8() == 0)
    {
      func_019DC0(4, 0);
    }
  }
  else
  {
    func_0B7C50((struct Obj *) D_00315070, (int) f);
  }
  obj = (char *) func_0B89B0((struct vec *) D_00315070);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_12F9E8(0, f);
    }
  }
}
