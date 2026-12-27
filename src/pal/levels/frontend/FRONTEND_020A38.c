/* RAC5 role
 * Symbol: func_020A38
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_001878 polls this each frame. func_020A08 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_015308.
 * Scope: SCES_550.19, FRONTEND.REL + 0x021B68
 */
extern unsigned char D_00032820;

int func_020918(void);
int func_020B80(void);
int func_0209B0(void);
int func_020A08(int a0);
int func_015308(int a0, int a1, int a2);
int func_0206D8(void);
void func_0208E0(void);
int func_020968(void);
void func_020948(void);

void func_020A38(void)
{
    int r;

    if (D_00032820 != 0) {
        if (func_020918() != 0) {
            func_020B80();
            r = func_020A08(func_0209B0());
            func_015308(2, r, 0x164B);
            if (func_0209B0() == 0x20000) {
                func_0206D8();
            }
            func_0208E0();
        } else {
            if (func_020968() != 0) {
                func_015308(2, 0x1AB2, 0x164B);
                func_0206D8();
                func_020948();
            }
        }
    }
}
