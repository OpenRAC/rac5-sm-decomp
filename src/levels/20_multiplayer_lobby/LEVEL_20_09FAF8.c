/* LEVEL_20:0x09FAF8 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00111320;
extern unsigned char D_00111418;
extern int D_00111330[];
extern int D_00111390[];
extern SaveMenu D_0019D1B8;
extern int D_001112F8;
extern int D_00111384;
extern unsigned char D_0011130A;
extern unsigned char D_00111308;
extern unsigned char D_00111328;
extern char D_001290E0[];

extern void func_08BC40(int *state);
extern int func_0E4DC8(char *menu, int *list);
extern void func_0E4D40(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_0E4CA0(SaveMenu *menu, int index);
extern char *func_07FDB8(int mode);
extern int func_0E3930(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00111418 = 1;
    if (D_00111320 != 0) {
        D_00111320 = 0;
        return;
    }

    func_08BC40(D_00111330);
    func_0E4DC8((char *)&D_0019D1B8, D_00111390);
    func_0E4D40((char *)&D_0019D1B8);

    if (D_001112F8 == 1)
        goto mode_write;
    if (D_001112F8 == 0)
        goto mode_read;
    if (D_001112F8 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00111384 = 4;
    goto configure;
mode_read3:
    D_00111384 = 1;
    goto configure;
mode_read:
    D_00111384 = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_0011130A);
    if (D_00111308 != 0)
        func_0E4CA0(&D_0019D1B8, 16);
    else if (D_00111328 != 0)
        func_0E4CA0(&D_0019D1B8, 13);
    else
        func_0E4CA0(&D_0019D1B8, 29);

    buffer = func_07FDB8(0);
    func_0E3930(0, D_001290E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0E3930(1, D_001290E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0E3930(2, D_001290E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_0E3930(3, D_001290E0, buffer);
}
