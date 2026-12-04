/* LEVEL_18:0x0B7DF0 -- placement copy of LEVEL_16_0B8E18.c: level start-up chain ending with event 0x59. */
extern char D_001B04B8[];
extern void func_0A8488(void *);
extern int func_10E728(int);
extern int func_0AAFF8(void);
extern void *func_111AA0(int index);
extern int func_115370(int);
extern void func_0A9E08(int, int);

void func_0B7DF0(void)
{
    func_0A8488(D_001B04B8);
    func_10E728(1);
    func_0A9E08(func_115370((int)(unsigned int)func_111AA0(func_0AAFF8())), 0x59);
}
