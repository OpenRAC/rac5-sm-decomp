/* Run the initialization dispatcher with the default priority. */
extern void func_10F0B0(int initialize, int priority);

void func_10F0E8(void)
{
    func_10F0B0(1, 65535);
}
