/* USA LEVEL_08.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0CE9D0..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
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

void func_0CA3B8(void)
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
