/* RAC5 role
 * Symbol: func_0A3B00
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_095940 reports that
 *   both handle words are set, it closes the slot with func_0A3880 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_017D88 if the slot was idle.
 * Evidence: func_097E88 is the accepted font string length function and
 *   func_0A4570 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A3B00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A3B00 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_0027E0A8[];
extern int D_0015B9E8[];
extern int D_0015B9F0[];
extern int D_0015B9F8[];
extern int D_0015BA00[];
extern int D_0015BA08[];
extern char *D_0015BA10[];
extern int D_0015BA20[];

extern long long func_095940(void);
extern void func_0A3880(void *value);
extern void func_0A39E0(void *value);
extern int func_0A4570(int index);
extern int func_097E88(void *text);
extern void func_017D88(void);

void func_0A3B00(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_095940()) {
        func_0A3880(0);
        return;
    }
    if (D_0027E0A8[slot].text != text) {
        func_0A39E0(0);
        D_0027E0A8[slot].text = D_0015BA10[slot];
        if (D_0015BA08[slot] == 0) {
            D_0015BA00[slot] = D_0015B9F8[slot];
            D_0015BA08[slot] = 1;
            D_0015B9F0[slot] = state;
            D_0015BA10[slot] = text;
            func_0A4570(6);
            D_0015BA20[slot] = func_097E88(D_0015BA10[slot]);
        }
        D_0027E0A8[slot].text = D_0015BA10[slot];
    }
    if (D_0015B9E8[slot] == 0)
        func_017D88();
    D_0015B9E8[slot] = 2;
}
