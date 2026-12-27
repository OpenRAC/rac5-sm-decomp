/* RAC5 role
 * Symbol: func_128B68
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_024890 polls this each frame. func_128B38 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0D0DA8.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x129DC8
 */
extern unsigned char D_001D7CD8;

int func_128A48(void);
int func_128CC0(void);
int func_128AE0(void);
int func_128B38(int a0);
int func_0D0DA8(int a0, int a1, int a2);
int func_128818(void);
void func_128A10(void);
int func_128A98(void);
void func_128A78(void);

void func_128B68(void)
{
    int r;

    if (D_001D7CD8 != 0) {
        if (func_128A48() != 0) {
            func_128CC0();
            r = func_128B38(func_128AE0());
            func_0D0DA8(2, r, 0x164B);
            if (func_128AE0() == 0x20000) {
                func_128818();
            }
            func_128A10();
        } else {
            if (func_128A98() != 0) {
                func_0D0DA8(2, 0x1AB2, 0x164B);
                func_128818();
                func_128A78();
            }
        }
    }
}
