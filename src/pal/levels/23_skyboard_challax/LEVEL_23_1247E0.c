/* RAC5 role
 * Symbol: func_1247E0
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_024CB8 polls this each frame. func_1247B0 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0CE270.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x125A38
 */
extern unsigned char D_001DA458;

int func_1246C0(void);
int func_124938(void);
int func_124758(void);
int func_1247B0(int a0);
int func_0CE270(int a0, int a1, int a2);
int func_124490(void);
void func_124688(void);
int func_124710(void);
void func_1246F0(void);

void func_1247E0(void)
{
    int r;

    if (D_001DA458 != 0) {
        if (func_1246C0() != 0) {
            func_124938();
            r = func_1247B0(func_124758());
            func_0CE270(2, r, 0x164B);
            if (func_124758() == 0x20000) {
                func_124490();
            }
            func_124688();
        } else {
            if (func_124710() != 0) {
                func_0CE270(2, 0x1AB2, 0x164B);
                func_124490();
                func_1246F0();
            }
        }
    }
}
