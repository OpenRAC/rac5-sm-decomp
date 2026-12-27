/* RAC5 role
 * Symbol: func_129738
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_0252E0 polls this each frame. func_129708 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D1D40.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x12A9F0
 */
extern unsigned char D_001F5C58;

int func_129618(void);
int func_129890(void);
int func_1296B0(void);
int func_129708(int a0);
int func_0D1D40(int a0, int a1, int a2);
int func_1293E8(void);
void func_1295E0(void);
int func_129668(void);
void func_129648(void);

void func_129738(void)
{
    int r;

    if (D_001F5C58 != 0) {
        if (func_129618() != 0) {
            func_129890();
            r = func_129708(func_1296B0());
            func_0D1D40(2, r, 0x164B);
            if (func_1296B0() == 0x20000) {
                func_1293E8();
            }
            func_1295E0();
        } else {
            if (func_129668() != 0) {
                func_0D1D40(2, 0x1AB2, 0x164B);
                func_1293E8();
                func_129648();
            }
        }
    }
}
