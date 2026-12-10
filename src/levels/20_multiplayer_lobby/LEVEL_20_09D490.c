/* USA LEVEL_20.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x09D490..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_067228(int id);
extern int func_08F6B0(int value);
extern int func_0964D8(void);
extern void func_016950(int a, int b);
extern int func_092C28(struct Obj *p, int arg);
extern int func_093988(struct vec *p);
extern int func_0E3BC8(unsigned int index, unsigned int value);
extern char D_0019A930[];

void func_0CA3B8(void)
{
  unsigned int f = func_067228(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_08F6B0(7);
    func_08F6B0(0);
    func_016950(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_08F6B0(7);
    func_08F6B0(0);
    if (func_0964D8() == 0)
    {
      func_016950(4, 0);
    }
  }
  else
  {
    func_092C28((struct Obj *) D_0019A930, (int) f);
  }
  obj = (char *) func_093988((struct vec *) D_0019A930);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_0E3BC8(0, f);
    }
  }
}
