/* Run the initialization dispatcher with the default priority. */
extern void func_10EC80(int initialize, int priority);

void func_10ECB8(void)
{
    func_10EC80(1, 65535);
}
