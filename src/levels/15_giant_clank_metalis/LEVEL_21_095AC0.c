/* RAC5 role
 * Symbol: func_095AC0
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_087BF8 reports that
 *   both handle words are set, it closes the slot with func_095840 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_017958 if the slot was idle.
 * Evidence: func_08A140 is the accepted font string length function and
 *   func_096530 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x095AC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x095AC0 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_0023FD28[];
extern int D_001512E8[];
extern int D_001512F0[];
extern int D_001512F8[];
extern int D_00151300[];
extern int D_00151308[];
extern char *D_00151310[];
extern int D_00151320[];

extern long long func_087BF8(void);
extern void func_095840(void *value);
extern void func_0959A0(void *value);
extern int func_096530(int index);
extern int func_08A140(void *text);
extern void func_017958(void);

void func_095AC0(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_087BF8()) {
        func_095840(0);
        return;
    }
    if (D_0023FD28[slot].text != text) {
        func_0959A0(0);
        D_0023FD28[slot].text = D_00151310[slot];
        if (D_00151308[slot] == 0) {
            D_00151300[slot] = D_001512F8[slot];
            D_00151308[slot] = 1;
            D_001512F0[slot] = state;
            D_00151310[slot] = text;
            func_096530(6);
            D_00151320[slot] = func_08A140(D_00151310[slot]);
        }
        D_0023FD28[slot].text = D_00151310[slot];
    }
    if (D_001512E8[slot] == 0)
        func_017958();
    D_001512E8[slot] = 2;
}
