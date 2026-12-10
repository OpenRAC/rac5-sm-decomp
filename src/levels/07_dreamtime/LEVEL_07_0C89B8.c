/* LEVEL_07:0x0C89B8 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00214EC8;
extern unsigned char D_00214FC0;
extern int D_00214ED8[];
extern int D_00214F38[];
extern SaveMenu D_00341338;
extern int D_00214EA0;
extern int D_00214F2C;
extern unsigned char D_00214EB2;
extern unsigned char D_00214EB0;
extern unsigned char D_00214ED0;
extern char D_00228020[];

extern void func_0B4C40(int *state);
extern int func_138910(char *menu, int *list);
extern void func_138888(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_1387E8(SaveMenu *menu, int index);
extern char *func_0A83E0(int mode);
extern int func_136DD8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00214FC0 = 1;
    if (D_00214EC8 != 0) {
        D_00214EC8 = 0;
        return;
    }

    func_0B4C40(D_00214ED8);
    func_138910((char *)&D_00341338, D_00214F38);
    func_138888((char *)&D_00341338);

    if (D_00214EA0 == 1)
        goto mode_write;
    if (D_00214EA0 == 0)
        goto mode_read;
    if (D_00214EA0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00214F2C = 4;
    goto configure;
mode_read3:
    D_00214F2C = 1;
    goto configure;
mode_read:
    D_00214F2C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00214EB2);
    if (D_00214EB0 != 0)
        func_1387E8(&D_00341338, 16);
    else if (D_00214ED0 != 0)
        func_1387E8(&D_00341338, 13);
    else
        func_1387E8(&D_00341338, 29);

    buffer = func_0A83E0(0);
    func_136DD8(0, D_00228020, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_136DD8(1, D_00228020, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_136DD8(2, D_00228020, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_136DD8(3, D_00228020, buffer);
}
