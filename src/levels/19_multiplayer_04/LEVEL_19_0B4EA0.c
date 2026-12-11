/* LEVEL_19:0x0B4EA0 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001AFDC0;
extern unsigned char D_001AFEB8;
extern int D_001AFDD0[];
extern int D_001AFE30[];
extern SaveMenu D_00279AF8;
extern int D_001AFD98;
extern int D_001AFE24;
extern unsigned char D_001AFDAA;
extern unsigned char D_001AFDA8;
extern unsigned char D_001AFDC8;
extern char D_001C9260[];

extern void func_0A0DD8(int *state);
extern int func_112680(char *menu, int *list);
extern void func_1125F8(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_112558(SaveMenu *menu, int index);
extern char *func_094F50(int mode);
extern int func_1111E8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001AFEB8 = 1;
    if (D_001AFDC0 != 0) {
        D_001AFDC0 = 0;
        return;
    }

    func_0A0DD8(D_001AFDD0);
    func_112680((char *)&D_00279AF8, D_001AFE30);
    func_1125F8((char *)&D_00279AF8);

    if (D_001AFD98 == 1)
        goto mode_write;
    if (D_001AFD98 == 0)
        goto mode_read;
    if (D_001AFD98 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001AFE24 = 4;
    goto configure;
mode_read3:
    D_001AFE24 = 1;
    goto configure;
mode_read:
    D_001AFE24 = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001AFDAA);
    if (D_001AFDA8 != 0)
        func_112558(&D_00279AF8, 16);
    else if (D_001AFDC8 != 0)
        func_112558(&D_00279AF8, 13);
    else
        func_112558(&D_00279AF8, 29);

    buffer = func_094F50(0);
    func_1111E8(0, D_001C9260, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1111E8(1, D_001C9260, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1111E8(2, D_001C9260, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_1111E8(3, D_001C9260, buffer);
}
