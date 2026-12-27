/* RAC5 role
 * Symbol: func_136068
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_027228 polls this each frame. func_136038 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D94A0.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x137320
 */
extern unsigned char D_0021B358;

int func_135F48(void);
int func_1361C0(void);
int func_135FE0(void);
int func_136038(int a0);
int func_0D94A0(int a0, int a1, int a2);
int func_135D18(void);
void func_135F10(void);
int func_135F98(void);
void func_135F78(void);

void func_136068(void)
{
    int r;

    if (D_0021B358 != 0) {
        if (func_135F48() != 0) {
            func_1361C0();
            r = func_136038(func_135FE0());
            func_0D94A0(2, r, 0x164B);
            if (func_135FE0() == 0x20000) {
                func_135D18();
            }
            func_135F10();
        } else {
            if (func_135F98() != 0) {
                func_0D94A0(2, 0x1AB2, 0x164B);
                func_135D18();
                func_135F78();
            }
        }
    }
}
