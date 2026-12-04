/* Run the initialization dispatcher with the default priority. */
extern void func_1000D0(int initialize, int priority);

void func_100108(void)
{
    func_1000D0(1, 65535);
}
