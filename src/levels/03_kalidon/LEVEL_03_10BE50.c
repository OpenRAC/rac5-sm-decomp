/* Run the initialization dispatcher with the default priority. */
extern void func_10BE18(int initialize, int priority);

void func_10BE50(void)
{
    func_10BE18(1, 65535);
}
