/* RAC5 role
 * Symbol: func_133068
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_026C60 polls this each frame. func_133038 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D7440.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x134320
 */
extern unsigned char D_00207058;

int func_132F48(void);
int func_1331C0(void);
int func_132FE0(void);
int func_133038(int a0);
int func_0D7440(int a0, int a1, int a2);
int func_132D18(void);
void func_132F10(void);
int func_132F98(void);
void func_132F78(void);

void func_133068(void)
{
    int r;

    if (D_00207058 != 0) {
        if (func_132F48() != 0) {
            func_1331C0();
            r = func_133038(func_132FE0());
            func_0D7440(2, r, 0x164B);
            if (func_132FE0() == 0x20000) {
                func_132D18();
            }
            func_132F10();
        } else {
            if (func_132F98() != 0) {
                func_0D7440(2, 0x1AB2, 0x164B);
                func_132D18();
                func_132F78();
            }
        }
    }
}
