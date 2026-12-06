/* Run the initialization dispatcher with the default priority. */
extern void func_101D80(int initialize, int priority);

void func_101DB8(void)
{
    func_101D80(1, 65535);
}
