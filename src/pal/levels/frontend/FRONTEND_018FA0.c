/* RAC5 role
 * Symbol: func_018FA0
 * Name: PollSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the creation notice while busy and select state 29 on success. On
 *   failure open the retry prompt or post an error and close.
 * Evidence: Text 0x1A9C names save creation. D_00030438 selects state 21 instead of
 *   message 0x1A9D with OK (0x164B).
 * Scope: SCES_550.19, FRONTEND.REL + 0x01A118
 */
extern unsigned char D_00030438;

extern int func_0205B8(int arg);
extern int func_01F778(int id);
extern void func_0140E0(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_014118(int a);
extern int func_020638(void);
extern int func_0206D8(void);
extern void func_020988(void);
extern void func_0229A0(int *p, int a1);
extern int func_015308(int key, int state, int arg);
extern void func_0209E0(int value);
extern void func_0229D0(char *record);

void func_018FA0(int *o)
{
    if (func_0205B8(1) != 0) {
        func_0140E0(0, (const char *)(func_01F778(0x1A9C)), 0, 0);
        func_014118(4);
    } else if (func_020638() != 0) {
        if (D_00030438 != 0) {
            func_0206D8();
            func_020988();
            func_0229A0(o, 0x15);
        } else {
            func_015308(2, 0x1A9D, 0x164B);
            func_0206D8();
            func_020988();
            func_0209E0(1);
            func_0229D0((char *)o);
        }
    } else {
        func_0209E0(1);
        func_0229A0(o, 0x1D);
    }
}
