/* RAC5 role
 * Symbol: func_0F1F30
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_020E20 polls this each frame. func_0F1F00 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0B7A80.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0F3158
 */
extern unsigned char D_0015B9B8;

int func_0F1E10(void);
int func_0F2088(void);
int func_0F1EA8(void);
int func_0F1F00(int a0);
int func_0B7A80(int a0, int a1, int a2);
int func_0F1BE0(void);
void func_0F1DD8(void);
int func_0F1E60(void);
void func_0F1E40(void);

void func_0F1F30(void)
{
    int r;

    if (D_0015B9B8 != 0) {
        if (func_0F1E10() != 0) {
            func_0F2088();
            r = func_0F1F00(func_0F1EA8());
            func_0B7A80(2, r, 0x164B);
            if (func_0F1EA8() == 0x20000) {
                func_0F1BE0();
            }
            func_0F1DD8();
        } else {
            if (func_0F1E60() != 0) {
                func_0B7A80(2, 0x1AB2, 0x164B);
                func_0F1BE0();
                func_0F1E40();
            }
        }
    }
}
