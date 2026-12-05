/* LEVEL_16:0x17DD68. Advances the water wave phases and enqueues the update callback. */
extern float D_001BE3C0;
extern float D_001BE3BC;
extern void func_17DDB0(void *);
extern int func_073790(void *, void (*)(void *), unsigned int);

void func_17DD68(void *argument, float elapsed)
{
    D_001BE3BC += elapsed;
    D_001BE3C0 += elapsed;
    func_073790(argument, func_17DDB0, 0);
}
