/* LEVEL_02:0x0CD268 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_00215B88;
extern unsigned char D_00215C80;
extern int D_00215B98[];
extern int D_00215BF8[];
extern SaveMenu D_00342F38;
extern int D_00215B60;
extern int D_00215BEC;
extern unsigned char D_00215B72;
extern unsigned char D_00215B70;
extern unsigned char D_00215B90;
extern char D_002282A0[];

extern void func_0B94F0(int *state);
extern int func_13BCC0(char *menu, int *list);
extern void func_13BC38(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_13BB98(SaveMenu *menu, int index);
extern char *func_0ACCF0(int mode);
extern int func_13A188(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_00215C80 = 1;
    if (D_00215B88 != 0) {
        D_00215B88 = 0;
        return;
    }

    func_0B94F0(D_00215B98);
    func_13BCC0((char *)&D_00342F38, D_00215BF8);
    func_13BC38((char *)&D_00342F38);

    if (D_00215B60 == 1)
        goto mode_write;
    if (D_00215B60 == 0)
        goto mode_read;
    if (D_00215B60 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_00215BEC = 4;
    goto configure;
mode_read3:
    D_00215BEC = 1;
    goto configure;
mode_read:
    D_00215BEC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_00215B72);
    if (D_00215B70 != 0)
        func_13BB98(&D_00342F38, 16);
    else if (D_00215B90 != 0)
        func_13BB98(&D_00342F38, 13);
    else
        func_13BB98(&D_00342F38, 29);

    buffer = func_0ACCF0(0);
    func_13A188(0, D_002282A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_13A188(1, D_002282A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_13A188(2, D_002282A0, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_13A188(3, D_002282A0, buffer);
}
