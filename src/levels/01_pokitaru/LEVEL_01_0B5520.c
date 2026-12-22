/* RAC5 role
 * Symbol: func_0B5520
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A7330 reports that
 *   both handle words are set, it closes the slot with func_0B52A0 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01B770 if the slot was idle.
 * Evidence: func_0A9878 is the accepted font string length function and
 *   func_0B6020 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B5520; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B5520 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_003284E8[];
extern int D_001FC668[];
extern int D_001FC670[];
extern int D_001FC678[];
extern int D_001FC680[];
extern int D_001FC688[];
extern char *D_001FC690[];
extern int D_001FC6A0[];

extern long long func_0A7330(void);
extern void func_0B52A0(void *value);
extern void func_0B5400(void *value);
extern int func_0B6020(int index);
extern int func_0A9878(void *text);
extern void func_01B770(void);

void func_0B5520(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A7330()) {
        func_0B52A0(0);
        return;
    }
    if (D_003284E8[slot].text != text) {
        func_0B5400(0);
        D_003284E8[slot].text = D_001FC690[slot];
        if (D_001FC688[slot] == 0) {
            D_001FC680[slot] = D_001FC678[slot];
            D_001FC688[slot] = 1;
            D_001FC670[slot] = state;
            D_001FC690[slot] = text;
            func_0B6020(6);
            D_001FC6A0[slot] = func_0A9878(D_001FC690[slot]);
        }
        D_003284E8[slot].text = D_001FC690[slot];
    }
    if (D_001FC668[slot] == 0)
        func_01B770();
    D_001FC668[slot] = 2;
}
