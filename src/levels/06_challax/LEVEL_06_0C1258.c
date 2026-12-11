/* LEVEL_06:0x0C1258 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001EFAC8;
extern unsigned char D_001EFBC0;
extern int D_001EFAD8[];
extern int D_001EFB38[];
extern SaveMenu D_003187B8;
extern int D_001EFAA0;
extern int D_001EFB2C;
extern unsigned char D_001EFAB2;
extern unsigned char D_001EFAB0;
extern unsigned char D_001EFAD0;
extern char D_002021A0[];

extern void func_0AD420(int *state);
extern int func_12BFE0(char *menu, int *list);
extern void func_12BF58(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_12BEB8(SaveMenu *menu, int index);
extern char *func_0A0BB0(int mode);
extern int func_12A4A8(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001EFBC0 = 1;
    if (D_001EFAC8 != 0) {
        D_001EFAC8 = 0;
        return;
    }

    func_0AD420(D_001EFAD8);
    func_12BFE0((char *)&D_003187B8, D_001EFB38);
    func_12BF58((char *)&D_003187B8);

    if (D_001EFAA0 == 1)
        goto mode_write;
    if (D_001EFAA0 == 0)
        goto mode_read;
    if (D_001EFAA0 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001EFB2C = 4;
    goto configure;
mode_read3:
    D_001EFB2C = 1;
    goto configure;
mode_read:
    D_001EFB2C = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001EFAB2);
    if (D_001EFAB0 != 0)
        func_12BEB8(&D_003187B8, 16);
    else if (D_001EFAD0 != 0)
        func_12BEB8(&D_003187B8, 13);
    else
        func_12BEB8(&D_003187B8, 29);

    buffer = func_0A0BB0(0);
    func_12A4A8(0, D_002021A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12A4A8(1, D_002021A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12A4A8(2, D_002021A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12A4A8(3, D_002021A0, buffer);
}
