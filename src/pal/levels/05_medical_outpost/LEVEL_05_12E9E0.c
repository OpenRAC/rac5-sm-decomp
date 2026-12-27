/* RAC5 role
 * Symbol: func_12E9E0
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_025B70 polls this each frame. func_12E9B0 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D59E8.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x12FC98
 */
extern unsigned char D_001F60D8;

int func_12E8C0(void);
int func_12EB38(void);
int func_12E958(void);
int func_12E9B0(int a0);
int func_0D59E8(int a0, int a1, int a2);
int func_12E690(void);
void func_12E888(void);
int func_12E910(void);
void func_12E8F0(void);

void func_12E9E0(void)
{
    int r;

    if (D_001F60D8 != 0) {
        if (func_12E8C0() != 0) {
            func_12EB38();
            r = func_12E9B0(func_12E958());
            func_0D59E8(2, r, 0x164B);
            if (func_12E958() == 0x20000) {
                func_12E690();
            }
            func_12E888();
        } else {
            if (func_12E910() != 0) {
                func_0D59E8(2, 0x1AB2, 0x164B);
                func_12E690();
                func_12E8F0();
            }
        }
    }
}
