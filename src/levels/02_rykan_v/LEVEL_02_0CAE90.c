/* LEVEL_02:0x0CAE90 -- placement copy of LEVEL_01_0C4580.c: runs setup helpers and, when a data byte is set, runs four more helpers. */

extern char D_0021536C[];
extern unsigned int func_138860(int a0);
extern void func_0DD8E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_027210(void);
extern int func_0BC930(int index);
extern void func_0DD6C0(int a0);
extern void func_0C3488(int a0);
extern void func_01B188(int a0, int a1);

void func_0CAE90(void)
{
    unsigned int r;

    r = func_138860(0x2F6);
    func_0DD8E0(0, (const char *)r, 0, 0);
    func_027210();
    if (*(unsigned char *)D_0021536C != 0) {
        func_0BC930(0);
        func_0DD6C0(0);
        func_0C3488(0);
        func_01B188(4, 0);
    }
}
