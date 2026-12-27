/* RAC5 role
 * Symbol: func_12C000
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_025ED0 polls this each frame. func_12BFD0 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D46F0.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x12D2B8
 */
extern unsigned char D_001F0B58;

int func_12BEE0(void);
int func_12C158(void);
int func_12BF78(void);
int func_12BFD0(int a0);
int func_0D46F0(int a0, int a1, int a2);
int func_12BCB0(void);
void func_12BEA8(void);
int func_12BF30(void);
void func_12BF10(void);

void func_12C000(void)
{
    int r;

    if (D_001F0B58 != 0) {
        if (func_12BEE0() != 0) {
            func_12C158();
            r = func_12BFD0(func_12BF78());
            func_0D46F0(2, r, 0x164B);
            if (func_12BF78() == 0x20000) {
                func_12BCB0();
            }
            func_12BEA8();
        } else {
            if (func_12BF30() != 0) {
                func_0D46F0(2, 0x1AB2, 0x164B);
                func_12BCB0();
                func_12BF10();
            }
        }
    }
}
