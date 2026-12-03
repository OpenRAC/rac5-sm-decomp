/* Run the initialization dispatcher with the default priority. */
extern void func_18F628(int initialize, int priority);

void func_18F660(void)
{
    func_18F628(1, 65535);
}
