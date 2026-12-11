/* LEVEL_05:0x0C4F00 -- copy of the LEVEL_01_0C6958.c source, with this module's local names: start a memory-card operation: pick the mode and header option, then lay out three 0x5800-byte buffers. */
typedef struct SaveMenu SaveMenu;

extern unsigned char D_001EFF48;
extern unsigned char D_001F0040;
extern int D_001EFF58[];
extern int D_001EFFB8[];
extern SaveMenu D_003178F8;
extern int D_001EFF20;
extern int D_001EFFAC;
extern unsigned char D_001EFF32;
extern unsigned char D_001EFF30;
extern unsigned char D_001EFF50;
extern char D_00202220[];

extern void func_0B11A0(int *state);
extern int func_131288(char *menu, int *list);
extern void func_131200(char *menu);
extern void MEMCARD_SetWriteHeaderOnlyMode__Fb(int header_only);
extern void func_131160(SaveMenu *menu, int index);
extern char *func_0A49A0(int mode);
extern int func_12F750(unsigned int slot, char *name, char *buffer);

void func_0C6958(void)
{
    char *buffer;

    D_001F0040 = 1;
    if (D_001EFF48 != 0) {
        D_001EFF48 = 0;
        return;
    }

    func_0B11A0(D_001EFF58);
    func_131288((char *)&D_003178F8, D_001EFFB8);
    func_131200((char *)&D_003178F8);

    if (D_001EFF20 == 1)
        goto mode_write;
    if (D_001EFF20 == 0)
        goto mode_read;
    if (D_001EFF20 == 3)
        goto mode_read3;
    goto configure;

mode_write:
    D_001EFFAC = 4;
    goto configure;
mode_read3:
    D_001EFFAC = 1;
    goto configure;
mode_read:
    D_001EFFAC = 1;
configure:
    MEMCARD_SetWriteHeaderOnlyMode__Fb(D_001EFF32);
    if (D_001EFF30 != 0)
        func_131160(&D_003178F8, 16);
    else if (D_001EFF50 != 0)
        func_131160(&D_003178F8, 13);
    else
        func_131160(&D_003178F8, 29);

    buffer = func_0A49A0(0);
    func_12F750(0, D_00202220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12F750(1, D_00202220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12F750(2, D_00202220, buffer);
    buffer = (char *)(((unsigned int)buffer + 0x57FF) & ~0x7FFU);
    func_12F750(3, D_00202220, buffer);
}
