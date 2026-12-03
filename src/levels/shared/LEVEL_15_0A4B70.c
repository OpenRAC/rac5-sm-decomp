/* Invoke the level's registered startup initializer at priority 0xFFFF. */
extern void func_0A4B38(int initialize, int priority);

void func_0A4B70(void)
{
    func_0A4B38(1, 0xFFFF);
}
