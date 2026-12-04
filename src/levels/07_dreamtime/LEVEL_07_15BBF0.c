/* LEVEL_07:0x15BBF0 -- placement copy of LEVEL_01_159648.c: stores one hashed lookup result into two globals. */
extern int D_0021B774;
extern int D_0021B78C;
extern struct GDE_Sound *func_12D068(unsigned int);

void func_15BBF0(void)
{
    int v = ((int)func_12D068(0x56B82993u));

    D_0021B774 = v;
    D_0021B78C = v;
}
