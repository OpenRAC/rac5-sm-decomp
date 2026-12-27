/* RAC5 role
 * Symbol: func_139418
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_027538 polls this each frame. func_1393E8 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0DDDD0.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x13A6E0
 */
extern unsigned char D_0021C018;

int func_1392F8(void);
int func_139570(void);
int func_139390(void);
int func_1393E8(int a0);
int func_0DDDD0(int a0, int a1, int a2);
int func_1390C8(void);
void func_1392C0(void);
int func_139348(void);
void func_139328(void);

void func_139418(void)
{
    int r;

    if (D_0021C018 != 0) {
        if (func_1392F8() != 0) {
            func_139570();
            r = func_1393E8(func_139390());
            func_0DDDD0(2, r, 0x164B);
            if (func_139390() == 0x20000) {
                func_1390C8();
            }
            func_1392C0();
        } else {
            if (func_139348() != 0) {
                func_0DDDD0(2, 0x1AB2, 0x164B);
                func_1390C8();
                func_139328();
            }
        }
    }
}
