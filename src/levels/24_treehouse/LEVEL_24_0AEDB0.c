/* RAC5 role
 * Symbol: func_0AEDB0
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A0BA8 reports that
 *   both handle words are set, it closes the slot with func_0AEB30 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019D60 if the slot was idle.
 * Evidence: func_0A30F0 is the accepted font string length function and
 *   func_0AF8B0 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0AEDB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0AEDB0 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_002F43A8[];
extern int D_001CD2E8[];
extern int D_001CD2F0[];
extern int D_001CD2F8[];
extern int D_001CD300[];
extern int D_001CD308[];
extern char *D_001CD310[];
extern int D_001CD320[];

extern long long func_0A0BA8(void);
extern void func_0AEB30(void *value);
extern void func_0AEC90(void *value);
extern int func_0AF8B0(int index);
extern int func_0A30F0(void *text);
extern void func_019D60(void);

void func_0AEDB0(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A0BA8()) {
        func_0AEB30(0);
        return;
    }
    if (D_002F43A8[slot].text != text) {
        func_0AEC90(0);
        D_002F43A8[slot].text = D_001CD310[slot];
        if (D_001CD308[slot] == 0) {
            D_001CD300[slot] = D_001CD2F8[slot];
            D_001CD308[slot] = 1;
            D_001CD2F0[slot] = state;
            D_001CD310[slot] = text;
            func_0AF8B0(6);
            D_001CD320[slot] = func_0A30F0(D_001CD310[slot]);
        }
        D_002F43A8[slot].text = D_001CD310[slot];
    }
    if (D_001CD2E8[slot] == 0)
        func_019D60();
    D_001CD2E8[slot] = 2;
}
