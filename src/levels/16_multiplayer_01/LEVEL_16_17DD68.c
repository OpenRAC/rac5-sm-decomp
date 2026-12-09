/* USA LEVEL_16.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_1C6648.c
   (LEVEL_01.REL 0x1C6648), placed at 0x17DD68..+68. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x1C6648. Advances the water wave phases and enqueues the update callback. */
extern float D_001BE3C0;
extern float D_001BE3BC;
extern void D_0017DDB0(void *);
extern int func_073790(void *, void (*)(void *), unsigned int);

void func_1C6648(void *argument, float elapsed)
{
    D_001BE3BC += elapsed;
    D_001BE3C0 += elapsed;
    func_073790(argument, D_0017DDB0, 0);
}
