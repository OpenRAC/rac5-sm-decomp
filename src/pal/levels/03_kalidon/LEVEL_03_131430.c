/* RAC5 role
 * Symbol: func_131430
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_026B40 polls this each frame. func_131400 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D7228.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1326F8
 */
extern unsigned char D_0021F6D8;

int func_131310(void);
int func_131588(void);
int func_1313A8(void);
int func_131400(int a0);
int func_0D7228(int a0, int a1, int a2);
int func_1310E0(void);
void func_1312D8(void);
int func_131360(void);
void func_131340(void);

void func_131430(void)
{
    int r;

    if (D_0021F6D8 != 0) {
        if (func_131310() != 0) {
            func_131588();
            r = func_131400(func_1313A8());
            func_0D7228(2, r, 0x164B);
            if (func_1313A8() == 0x20000) {
                func_1310E0();
            }
            func_1312D8();
        } else {
            if (func_131360() != 0) {
                func_0D7228(2, 0x1AB2, 0x164B);
                func_1310E0();
                func_131340();
            }
        }
    }
}
