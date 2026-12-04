/* Run the initialization dispatcher with the default priority. */
extern void func_110038(int initialize, int priority);

void func_110070(void)
{
    func_110038(1, 65535);
}
