/* Run the initialization dispatcher with the default priority. */
extern void func_100908(int initialize, int priority);

void func_100940(void)
{
    func_100908(1, 65535);
}
