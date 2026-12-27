/* RAC5 role
 * Symbol: func_0C2930
 * Name: PollCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Display the formatting notice while busy and enter state 8 on success. On
 *   failure offer a retry or post the format error.
 * Evidence: func_1286F8 keeps 0x1AB4 visible. When func_128778 signals failure,
 *   D_001D1830 selects state 20 or the alert 0x1AB7 with OK (0x164B).
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C3658
 */
extern unsigned char D_001D1830;
extern int func_1286F8(int a0);
extern int func_127FB0(int a0);
extern void func_0D08A8(int mode, const char *text, const char *first_option, const char *second_option);
extern void func_0D08E0(int a0);
extern int func_128778(void);
extern int func_128818(void);
extern void func_128AB8(void);
extern void func_128B10(int value);
extern void func_12B1E0(int *p, int a1);
extern void func_12B210(char *record);
extern int func_0D0DA8(int key, int state, int arg);

void func_0C2930(char *obj)
{
    if (func_1286F8(1) != 0) {
        func_0D08A8(0, (const char *)(func_127FB0(0x1AB4)), 0, 0);
        func_0D08E0(4);
        return;
    }
    if (func_128778() != 0) {
        if (D_001D1830 != 0) {
            func_128818();
            func_128AB8();
            func_12B1E0((int *)obj, 0x14);
        } else {
            func_0D0DA8(2, 0x1AB7, 0x164B);
            func_128818();
            func_128AB8();
            func_128B10(1);
            func_12B210(obj);
        }
    } else {
        func_12B1E0((int *)obj, 8);
    }
}
