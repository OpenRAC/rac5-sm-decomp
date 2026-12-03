/* Run the initialization dispatcher with the default priority. */
extern void func_104DE0(int initialize, int priority);

void func_104E18(void)
{
    func_104DE0(1, 65535);
}
