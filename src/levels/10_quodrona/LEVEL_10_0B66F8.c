/* RAC5 role
 * Symbol: func_0B66F8
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A8448 reports that
 *   both handle words are set, it closes the slot with func_0B6478 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01ADF0 if the slot was idle.
 * Evidence: func_0AA990 is the accepted font string length function and
 *   func_0B71F8 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0B66F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0B66F8 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_003318E8[];
extern int D_00205668[];
extern int D_00205670[];
extern int D_00205678[];
extern int D_00205680[];
extern int D_00205688[];
extern char *D_00205690[];
extern int D_002056A0[];

extern long long func_0A8448(void);
extern void func_0B6478(void *value);
extern void func_0B65D8(void *value);
extern int func_0B71F8(int index);
extern int func_0AA990(void *text);
extern void func_01ADF0(void);

void func_0B66F8(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A8448()) {
        func_0B6478(0);
        return;
    }
    if (D_003318E8[slot].text != text) {
        func_0B65D8(0);
        D_003318E8[slot].text = D_00205690[slot];
        if (D_00205688[slot] == 0) {
            D_00205680[slot] = D_00205678[slot];
            D_00205688[slot] = 1;
            D_00205670[slot] = state;
            D_00205690[slot] = text;
            func_0B71F8(6);
            D_002056A0[slot] = func_0AA990(D_00205690[slot]);
        }
        D_003318E8[slot].text = D_00205690[slot];
    }
    if (D_00205668[slot] == 0)
        func_01ADF0();
    D_00205668[slot] = 2;
}
