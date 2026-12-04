/* Run the initialization dispatcher with the default priority. */
extern void func_220B48(int initialize, int priority);

void func_220B80(void)
{
    func_220B48(1, 65535);
}
