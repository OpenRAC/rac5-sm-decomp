/* RAC5 role
 * Symbol: func_10A538
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_0218F0 polls this each frame. func_10A508 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0C5980.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x10B790
 */
extern unsigned char D_00166038;

int func_10A418(void);
int func_10A690(void);
int func_10A4B0(void);
int func_10A508(int a0);
int func_0C5980(int a0, int a1, int a2);
int func_10A1E8(void);
void func_10A3E0(void);
int func_10A468(void);
void func_10A448(void);

void func_10A538(void)
{
    int r;

    if (D_00166038 != 0) {
        if (func_10A418() != 0) {
            func_10A690();
            r = func_10A508(func_10A4B0());
            func_0C5980(2, r, 0x164B);
            if (func_10A4B0() == 0x20000) {
                func_10A1E8();
            }
            func_10A3E0();
        } else {
            if (func_10A468() != 0) {
                func_0C5980(2, 0x1AB2, 0x164B);
                func_10A1E8();
                func_10A448();
            }
        }
    }
}
