/* LEVEL_18:0x0B45A0 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001B00C0;
extern unsigned char D_001B01B8;
extern int D_001B00D0[];
extern int D_001B0130[];
extern SaveMenu D_00279CF8;
extern int D_001B0098;
extern int D_001B0124;
extern unsigned char D_001B00AA;
extern unsigned char D_001B00A8;
extern unsigned char D_001B00C8;
extern char D_001C95E0[];

extern void func_0A0558(int *state);
extern int func_110C90(char *menu, int *list);
extern void func_110C08(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_110B68(SaveMenu *menu, int index);
extern char *func_0946D0(int mode);
extern int func_10F7F8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001B01B8 = 1;
    if (D_001B00C0 != 0) {
        D_001B00C0 = 0;
        return;
    }

    func_0A0558(D_001B00D0);
    func_110C90((char *)&D_00279CF8, D_001B0130);
    func_110C08((char *)&D_00279CF8);

    if (D_001B0098 == 1)
        goto mode_write;
    if (D_001B0098 == 0)
        goto mode_read;
    if (D_001B0098 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001B0124 = 4;
    goto configure;
mode_read3:
    D_001B0124 = 1;
    goto configure;
mode_read:
    D_001B0124 = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001B00AA);
    if (D_001B00A8 != 0)
        func_110B68(&D_00279CF8, 16);
    else if (D_001B00C8 != 0)
        func_110B68(&D_00279CF8, 13);
    else
        func_110B68(&D_00279CF8, 29);

    buffer = func_0946D0(0);
    func_10F7F8(0, D_001C95E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10F7F8(1, D_001C95E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10F7F8(2, D_001C95E0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_10F7F8(3, D_001C95E0, buffer);
}
