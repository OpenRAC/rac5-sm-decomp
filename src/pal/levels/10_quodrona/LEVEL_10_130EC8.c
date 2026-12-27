/* RAC5 role
 * Symbol: func_130EC8
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_026540 polls this each frame. func_130E98 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D8880.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x132190
 */
extern unsigned char D_0020FCB8;

int func_130DA8(void);
int func_131020(void);
int func_130E40(void);
int func_130E98(int a0);
int func_0D8880(int a0, int a1, int a2);
int func_130B78(void);
void func_130D70(void);
int func_130DF8(void);
void func_130DD8(void);

void func_130EC8(void)
{
    int r;

    if (D_0020FCB8 != 0) {
        if (func_130DA8() != 0) {
            func_131020();
            r = func_130E98(func_130E40());
            func_0D8880(2, r, 0x164B);
            if (func_130E40() == 0x20000) {
                func_130B78();
            }
            func_130D70();
        } else {
            if (func_130DF8() != 0) {
                func_0D8880(2, 0x1AB2, 0x164B);
                func_130B78();
                func_130DD8();
            }
        }
    }
}
