/* USA LEVEL_18.REL copy of the accepted LEVEL_02.REL source src/levels/02_ryllus/LEVEL_02_0CA3B8.c
   (LEVEL_02.REL 0x0CA3B8), placed at 0x0B1F38..+180. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_02:0x0CA3B8 -- forwards the observed flag and field values to local helpers. */
struct Obj;
struct vec;

extern unsigned int func_078F38(int id);
extern int func_0A40A8(int value);
extern int func_0AAF80(void);
extern void func_0181E0(int a, int b);
extern int func_0A76D0(struct Obj *p, int arg);
extern int func_0A8430(struct vec *p);
extern int func_10FA90(unsigned int index, unsigned int value);
extern char D_00277470[];

void func_0CA3B8(void)
{
  unsigned int f = func_078F38(0x6B10);
  char *obj;
  if (f & 8)
  {
    func_0A40A8(7);
    func_0A40A8(0);
    func_0181E0(4, 0);
  }
  else
    if (f & 0x1000)
  {
    func_0A40A8(7);
    func_0A40A8(0);
    if (func_0AAF80() == 0)
    {
      func_0181E0(4, 0);
    }
  }
  else
  {
    func_0A76D0((struct Obj *) D_00277470, (int) f);
  }
  obj = (char *) func_0A8430((struct vec *) D_00277470);
  if (obj != 0)
  {
    f = *((unsigned int *) (obj + 0xD4));
    if (f != 0)
    {
      func_10FA90(0, f);
    }
  }
}
