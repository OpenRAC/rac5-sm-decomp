/* Run the initialization dispatcher with the default priority. */
extern void func_105C00(int initialize, int priority);

void func_105C38(void)
{
    func_105C00(1, 65535);
}
