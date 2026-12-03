/* Run the initialization dispatcher with the default priority. */
extern void func_100B10(int initialize, int priority);

void func_100B48(void)
{
    func_100B10(1, 65535);
}
