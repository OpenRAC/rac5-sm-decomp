/* RAC5 role
 * Symbol: func_0AFD48
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A1B00 reports that
 *   both handle words are set, it closes the slot with func_0AFAC8 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019F70 if the slot was idle.
 * Evidence: func_0A4048 is the accepted font string length function and
 *   func_0B0848 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0AFD48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0AFD48 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00315268[];
extern int D_001EB568[];
extern int D_001EB570[];
extern int D_001EB578[];
extern int D_001EB580[];
extern int D_001EB588[];
extern char *D_001EB590[];
extern int D_001EB5A0[];

extern long long func_0A1B00(void);
extern void func_0AFAC8(void *value);
extern void func_0AFC28(void *value);
extern int func_0B0848(int index);
extern int func_0A4048(void *text);
extern void func_019F70(void);

void func_0AFD48(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A1B00()) {
        func_0AFAC8(0);
        return;
    }
    if (D_00315268[slot].text != text) {
        func_0AFC28(0);
        D_00315268[slot].text = D_001EB590[slot];
        if (D_001EB588[slot] == 0) {
            D_001EB580[slot] = D_001EB578[slot];
            D_001EB588[slot] = 1;
            D_001EB570[slot] = state;
            D_001EB590[slot] = text;
            func_0B0848(6);
            D_001EB5A0[slot] = func_0A4048(D_001EB590[slot]);
        }
        D_00315268[slot].text = D_001EB590[slot];
    }
    if (D_001EB568[slot] == 0)
        func_019F70();
    D_001EB568[slot] = 2;
}
