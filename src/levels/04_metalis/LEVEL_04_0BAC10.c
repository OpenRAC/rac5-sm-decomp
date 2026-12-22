/* RAC5 role
 * Symbol: func_0BAC10
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0AC540 reports that
 *   both handle words are set, it closes the slot with func_0BA990 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01B3F0 if the slot was idle.
 * Evidence: func_0AEAC8 is the accepted font string length function and
 *   func_0BB828 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0BAC10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0BAC10 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00342CE8[];
extern int D_00215B28[];
extern int D_00215B30[];
extern int D_00215B38[];
extern int D_00215B40[];
extern int D_00215B48[];
extern char *D_00215B50[];
extern int D_00215B60[];

extern long long func_0AC540(void);
extern void func_0BA990(void *value);
extern void func_0BAAF0(void *value);
extern int func_0BB828(int index);
extern int func_0AEAC8(void *text);
extern void func_01B3F0(void);

void func_0BAC10(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0AC540()) {
        func_0BA990(0);
        return;
    }
    if (D_00342CE8[slot].text != text) {
        func_0BAAF0(0);
        D_00342CE8[slot].text = D_00215B50[slot];
        if (D_00215B48[slot] == 0) {
            D_00215B40[slot] = D_00215B38[slot];
            D_00215B48[slot] = 1;
            D_00215B30[slot] = state;
            D_00215B50[slot] = text;
            func_0BB828(6);
            D_00215B60[slot] = func_0AEAC8(D_00215B50[slot]);
        }
        D_00342CE8[slot].text = D_00215B50[slot];
    }
    if (D_00215B28[slot] == 0)
        func_01B3F0();
    D_00215B28[slot] = 2;
}
