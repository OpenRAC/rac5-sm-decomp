/* Run the initialization dispatcher with the default priority. */
extern void func_1EA028(int initialize, int priority);

void func_1EA060(void)
{
    func_1EA028(1, 65535);
}
