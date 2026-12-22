/* RAC5 role
 * Symbol: func_0A3900
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_095100 reports that
 *   both handle words are set, it closes the slot with func_0A3680 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019760 if the slot was idle.
 * Evidence: func_097460 is the accepted font string length function and
 *   func_0A4590 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A3900; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A3900 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00267728[];
extern int D_0019DCE8[];
extern int D_0019DCF0[];
extern int D_0019DCF8[];
extern int D_0019DD00[];
extern int D_0019DD08[];
extern char *D_0019DD10[];
extern int D_0019DD20[];

extern long long func_095100(void);
extern void func_0A3680(void *value);
extern void func_0A37E0(void *value);
extern int func_0A4590(int index);
extern int func_097460(void *text);
extern void func_019760(void);

void func_0A3900(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_095100()) {
        func_0A3680(0);
        return;
    }
    if (D_00267728[slot].text != text) {
        func_0A37E0(0);
        D_00267728[slot].text = D_0019DD10[slot];
        if (D_0019DD08[slot] == 0) {
            D_0019DD00[slot] = D_0019DCF8[slot];
            D_0019DD08[slot] = 1;
            D_0019DCF0[slot] = state;
            D_0019DD10[slot] = text;
            func_0A4590(6);
            D_0019DD20[slot] = func_097460(D_0019DD10[slot]);
        }
        D_00267728[slot].text = D_0019DD10[slot];
    }
    if (D_0019DCE8[slot] == 0)
        func_019760();
    D_0019DCE8[slot] = 2;
}
