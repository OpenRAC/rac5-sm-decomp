/* Run the initialization dispatcher with the default priority. */
extern void func_10F518(int initialize, int priority);

void func_10F550(void)
{
    func_10F518(1, 65535);
}
