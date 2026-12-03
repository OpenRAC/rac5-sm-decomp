/* Invoke the level's registered startup initializer at priority 0xFFFF. */
extern void func_0BBC30(int initialize, int priority);

void func_0BBC68(void)
{
    func_0BBC30(1, 0xFFFF);
}
