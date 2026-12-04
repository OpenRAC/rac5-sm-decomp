/* Invoke the level's registered startup initializer at priority 0xFFFF. */
extern void func_075378(int initialize, int priority);

void func_0753B0(void)
{
    func_075378(1, 0xFFFF);
}
