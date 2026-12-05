/* LEVEL_01:0x1C6648. Advances the water wave phases and enqueues the update callback. */
extern float D_00208F88;
extern float D_00208F84;
extern void func_1C6690(void *);
extern int func_080C48(void *, void (*)(void *), unsigned int);

void func_1C6648(void *argument, float elapsed)
{
    D_00208F84 += elapsed;
    D_00208F88 += elapsed;
    func_080C48(argument, func_1C6690, 0);
}
