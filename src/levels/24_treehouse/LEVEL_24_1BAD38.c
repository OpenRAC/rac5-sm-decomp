/* Run the initialization dispatcher with the default priority. */
extern void func_1BAD00(int initialize, int priority);

void func_1BAD38(void)
{
    func_1BAD00(1, 65535);
}
