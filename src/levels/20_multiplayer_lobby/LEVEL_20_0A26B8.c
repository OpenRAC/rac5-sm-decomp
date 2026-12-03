/* LEVEL_20:0x0A26B8 -- placement copy of LEVEL_16_0B8188.c: fetches three handles, then issues two configuration calls with them. */

int func_0E2118(int key);
void func_0B0B78(int mode, const char *text, const char *first_option, const char *second_option);
void func_0B0BB0(int v);

void func_0A26B8(void)
{
    int x;
    int y;
    int z;

    x = func_0E2118(0xA4B);
    y = func_0E2118(0x9FE);
    z = func_0E2118(0x218);
    func_0B0B78(3, (const char *)x, (const char *)y, (const char *)z);
    func_0B0BB0(10);
}
