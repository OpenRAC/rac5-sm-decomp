/* Run the initialization dispatcher with the default priority. */
extern void func_1F2038(int initialize, int priority);

void func_1F2070(void)
{
    func_1F2038(1, 65535);
}
