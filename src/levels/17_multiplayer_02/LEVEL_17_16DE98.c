/* Run the initialization dispatcher with the default priority. */
extern void func_16DE60(int initialize, int priority);

void func_16DE98(void)
{
    func_16DE60(1, 65535);
}
