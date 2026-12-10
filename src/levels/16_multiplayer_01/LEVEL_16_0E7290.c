/* USA LEVEL_16.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0FE850.c
   (LEVEL_01.REL 0x0FE850), placed at 0x0E7290..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x0FE850 -- placement copy of LEVEL_15_126950.c: runs one request through a temporary context with two
   local callbacks and returns the result of the final helper. */
extern void D_000E6BB0(void);
extern void D_000E6AD0(void);
extern void func_087530(void *context, void *arg, void (*callback)(void), int size,
                        int flags, int limit, void (*finish)(void));
extern int func_087708(void *context);

int func_0FE850(void *arg)
{
    char context[0x10];

    func_087530(context, arg, D_000E6BB0, 0x14, 0, -1, D_000E6AD0);
    return func_087708(context);
}
