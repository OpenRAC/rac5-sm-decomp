/* Run the initialization dispatcher with the default priority. */
extern void func_16EF60(int initialize, int priority);

void func_16EF98(void)
{
    func_16EF60(1, 65535);
}
