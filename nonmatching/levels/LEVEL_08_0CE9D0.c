/* LEVEL_08.REL:0x0CE9D0. Placement of the accepted Rykan V input handler. The indexed record lookup produces a word used as an address by the caller.
 * Isolated pinned / gnu-ee-trial link reproduces all 180 bytes.
 * Reopen for integration after the placement-local bindings and callers are reviewed.
 */
/* LEVEL_02:0x0CE9D0 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_090070(int id);
extern int func_0C0F10(int value);
extern int func_0C7A48(void);
extern void func_01B1A0(int a, int b);
extern int func_0C4598(struct Obj *p, int arg);
extern int func_0C52F8(struct vec *p);
extern int func_1455A8(unsigned int index, unsigned int value);
extern char D_00378430[];

void func_0CE9D0(void)
{
  unsigned int f = func_090070(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0C0F10(7);
    func_0C0F10(0);
    func_01B1A0(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0C0F10(7);
    func_0C0F10(0);
    if (func_0C7A48() == 0)
    {
      func_01B1A0(4, 0);
    }
  }
  else
  {
    func_0C4598((struct Obj *) D_00378430, (int) f);
  }
  obj = (char *) func_0C52F8((struct vec *) D_00378430);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_1455A8(0, f);
    }
  }
}
