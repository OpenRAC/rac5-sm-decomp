/* Run the initialization dispatcher with the default priority. */
extern void func_1000C0(int initialize, int priority);

void func_1000F8(void)
{
    func_1000C0(1, 65535);
}
