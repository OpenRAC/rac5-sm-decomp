/* Run the initialization dispatcher with the default priority. */
extern void func_108F00(int initialize, int priority);

void func_108F38(void)
{
    func_108F00(1, 65535);
}
