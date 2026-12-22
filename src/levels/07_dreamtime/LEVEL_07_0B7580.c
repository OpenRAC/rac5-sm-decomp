/* RAC5 role
 * Symbol: func_0B7580
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A9330 reports that
 *   both handle words are set, it closes the slot with func_0B7300 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01BE30 if the slot was idle.
 * Evidence: func_0AB878 is the accepted font string length function and
 *   func_0B8080 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B7580; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B7580 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_0033DDE8[];
extern int D_00210968[];
extern int D_00210970[];
extern int D_00210978[];
extern int D_00210980[];
extern int D_00210988[];
extern char *D_00210990[];
extern int D_002109A0[];

extern long long func_0A9330(void);
extern void func_0B7300(void *value);
extern void func_0B7460(void *value);
extern int func_0B8080(int index);
extern int func_0AB878(void *text);
extern void func_01BE30(void);

void func_0B7580(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A9330()) {
        func_0B7300(0);
        return;
    }
    if (D_0033DDE8[slot].text != text) {
        func_0B7460(0);
        D_0033DDE8[slot].text = D_00210990[slot];
        if (D_00210988[slot] == 0) {
            D_00210980[slot] = D_00210978[slot];
            D_00210988[slot] = 1;
            D_00210970[slot] = state;
            D_00210990[slot] = text;
            func_0B8080(6);
            D_002109A0[slot] = func_0AB878(D_00210990[slot]);
        }
        D_0033DDE8[slot].text = D_00210990[slot];
    }
    if (D_00210968[slot] == 0)
        func_01BE30();
    D_00210968[slot] = 2;
}
