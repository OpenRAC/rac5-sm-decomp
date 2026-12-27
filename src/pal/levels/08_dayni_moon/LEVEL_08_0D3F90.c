/* RAC5 role
 * Symbol: func_0D3F90
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_144130 keeps 0x1AB4 visible. When func_1441B0 signals failure,
 *   D_00249A70 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4D18
 */
extern unsigned char D_00249A70;
extern int func_144130(int a0);
extern int func_1439E8(int a0);
extern void func_0E1F10(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0E1F48(int a0);
extern int func_1441B0(void);
extern int func_144250(void);
extern void func_1444F0(void);
extern void func_144548(int value);
extern void func_146C18(int *p, int a1);
extern void func_146C48(char *record);
extern int func_0E2410(int key, int state, int arg);

void func_0D3F90(char *obj)
{
    if (func_144130(1) != 0) {
        func_0E1F10(0, (const char *)(func_1439E8(0x1AB4)), 0, 0);
        func_0E1F48(4);
        return;
    }
    if (func_1441B0() != 0) {
        if (D_00249A70 != 0) {
            func_144250();
            func_1444F0();
            func_146C18((int *)obj, 0x14);
        } else {
            func_0E2410(2, 0x1AB7, 0x164B);
            func_144250();
            func_1444F0();
            func_144548(1);
            func_146C48(obj);
        }
    } else {
        func_146C18((int *)obj, 8);
    }
}
