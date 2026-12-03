/* Run the initialization dispatcher with the default priority. */
extern void func_1F3080(int initialize, int priority);

void func_1F30B8(void)
{
    func_1F3080(1, 65535);
}
