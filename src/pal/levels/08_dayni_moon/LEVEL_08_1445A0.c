/* RAC5 role
 * Symbol: func_1445A0
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_0274F0 polls this each frame. func_144570 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0E2410.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x145860
 */
extern unsigned char D_0024FF18;

int func_144480(void);
int func_1446F8(void);
int func_144518(void);
int func_144570(int a0);
int func_0E2410(int a0, int a1, int a2);
int func_144250(void);
void func_144448(void);
int func_1444D0(void);
void func_1444B0(void);

void func_1445A0(void)
{
    int r;

    if (D_0024FF18 != 0) {
        if (func_144480() != 0) {
            func_1446F8();
            r = func_144570(func_144518());
            func_0E2410(2, r, 0x164B);
            if (func_144518() == 0x20000) {
                func_144250();
            }
            func_144448();
        } else {
            if (func_1444D0() != 0) {
                func_0E2410(2, 0x1AB2, 0x164B);
                func_144250();
                func_1444B0();
            }
        }
    }
}
