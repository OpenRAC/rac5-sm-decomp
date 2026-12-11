/* LEVEL_03:0x0C6740 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00219248;
extern unsigned char D_00219340;
extern int D_00219258[];
extern int D_002192B8[];
extern SaveMenu D_003468B8;
extern int D_00219220;
extern int D_002192AC;
extern unsigned char D_00219232;
extern unsigned char D_00219230;
extern unsigned char D_00219250;
extern char D_0022C220[];

extern void func_0B29C8(int *state);
extern int func_133CD8(char *menu, int *list);
extern void func_133C50(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_133BB0(SaveMenu *menu, int index);
extern char *func_0A6160(int mode);
extern int func_1321A0(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00219340 = 1;
    if (D_00219248 != 0) {
        D_00219248 = 0;
        return;
    }

    func_0B29C8(D_00219258);
    func_133CD8((char *)&D_003468B8, D_002192B8);
    func_133C50((char *)&D_003468B8);

    if (D_00219220 == 1)
        goto mode_write;
    if (D_00219220 == 0)
        goto mode_read;
    if (D_00219220 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_002192AC = 4;
    goto configure;
mode_read3:
    D_002192AC = 1;
    goto configure;
mode_read:
    D_002192AC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00219232);
    if (D_00219230 != 0)
        func_133BB0(&D_003468B8, 16);
    else if (D_00219250 != 0)
        func_133BB0(&D_003468B8, 13);
    else
        func_133BB0(&D_003468B8, 29);

    buffer = func_0A6160(0);
    func_1321A0(0, D_0022C220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1321A0(1, D_0022C220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1321A0(2, D_0022C220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1321A0(3, D_0022C220, buffer);
}
