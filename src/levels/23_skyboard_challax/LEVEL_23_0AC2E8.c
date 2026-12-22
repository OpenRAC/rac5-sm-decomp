/* RAC5 role
 * Symbol: func_0AC2E8
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_09E0A0 reports that
 *   both handle words are set, it closes the slot with func_0AC068 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01A280 if the slot was idle.
 * Evidence: func_0A05E8 is the accepted font string length function and
 *   func_0ACDE8 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0AC2E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0AC2E8 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_002F9928[];
extern int D_001CFA68[];
extern int D_001CFA70[];
extern int D_001CFA78[];
extern int D_001CFA80[];
extern int D_001CFA88[];
extern char *D_001CFA90[];
extern int D_001CFAA0[];

extern long long func_09E0A0(void);
extern void func_0AC068(void *value);
extern void func_0AC1C8(void *value);
extern int func_0ACDE8(int index);
extern int func_0A05E8(void *text);
extern void func_01A280(void);

void func_0AC2E8(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_09E0A0()) {
        func_0AC068(0);
        return;
    }
    if (D_002F9928[slot].text != text) {
        func_0AC1C8(0);
        D_002F9928[slot].text = D_001CFA90[slot];
        if (D_001CFA88[slot] == 0) {
            D_001CFA80[slot] = D_001CFA78[slot];
            D_001CFA88[slot] = 1;
            D_001CFA70[slot] = state;
            D_001CFA90[slot] = text;
            func_0ACDE8(6);
            D_001CFAA0[slot] = func_0A05E8(D_001CFA90[slot]);
        }
        D_002F9928[slot].text = D_001CFA90[slot];
    }
    if (D_001CFA68[slot] == 0)
        func_01A280();
    D_001CFA68[slot] = 2;
}
