/* RAC5 role
 * Symbol: func_13F4E8
 * Name: PostCardAlerts
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: When monitoring is enabled, post an autosave warning or a general card error
 *   with an OK button and clear the pending indication.
 * Evidence: func_0268F0 polls this each frame. func_13F4B8 supplies the autosave text.
 *   The other branch queues 0x1AB2 with 0x164B through func_0DCD00.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x140798
 */
extern unsigned char D_00220478;

int func_13F3C8(void);
int func_13F640(void);
int func_13F460(void);
int func_13F4B8(int a0);
int func_0DCD00(int a0, int a1, int a2);
int func_13F198(void);
void func_13F390(void);
int func_13F418(void);
void func_13F3F8(void);

void func_13F4E8(void)
{
    int r;

    if (D_00220478 != 0) {
        if (func_13F3C8() != 0) {
            func_13F640();
            r = func_13F4B8(func_13F460());
            func_0DCD00(2, r, 0x164B);
            if (func_13F460() == 0x20000) {
                func_13F198();
            }
            func_13F390();
        } else {
            if (func_13F418() != 0) {
                func_0DCD00(2, 0x1AB2, 0x164B);
                func_13F198();
                func_13F3F8();
            }
        }
    }
}
