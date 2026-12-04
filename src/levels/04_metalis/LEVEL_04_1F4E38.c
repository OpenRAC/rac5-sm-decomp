/* Run the initialization dispatcher with the default priority. */
extern void func_1F4E00(int initialize, int priority);

void func_1F4E38(void)
{
    func_1F4E00(1, 65535);
}
