/* RAC5 role
 * Symbol: func_0A4420
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_095C08 reports that
 *   both handle words are set, it closes the slot with func_0A41A0 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019DE0 if the slot was idle.
 * Evidence: func_097F68 is the accepted font string length function and
 *   func_0A50B0 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A4420; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A4420 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00276428[];
extern int D_001AA6E8[];
extern int D_001AA6F0[];
extern int D_001AA6F8[];
extern int D_001AA700[];
extern int D_001AA708[];
extern char *D_001AA710[];
extern int D_001AA720[];

extern long long func_095C08(void);
extern void func_0A41A0(void *value);
extern void func_0A4300(void *value);
extern int func_0A50B0(int index);
extern int func_097F68(void *text);
extern void func_019DE0(void);

void func_0A4420(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_095C08()) {
        func_0A41A0(0);
        return;
    }
    if (D_00276428[slot].text != text) {
        func_0A4300(0);
        D_00276428[slot].text = D_001AA710[slot];
        if (D_001AA708[slot] == 0) {
            D_001AA700[slot] = D_001AA6F8[slot];
            D_001AA708[slot] = 1;
            D_001AA6F0[slot] = state;
            D_001AA710[slot] = text;
            func_0A50B0(6);
            D_001AA720[slot] = func_097F68(D_001AA710[slot]);
        }
        D_00276428[slot].text = D_001AA710[slot];
    }
    if (D_001AA6E8[slot] == 0)
        func_019DE0();
    D_001AA6E8[slot] = 2;
}
