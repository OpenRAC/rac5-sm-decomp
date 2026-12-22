/* RAC5 role
 * Symbol: func_0B5308
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A70B0 reports that
 *   both handle words are set, it closes the slot with func_0B5088 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01B4D8 if the slot was idle.
 * Evidence: func_0A95F8 is the accepted font string length function and
 *   func_0B5E08 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B5308; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B5308 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00343368[];
extern int D_00214CE8[];
extern int D_00214CF0[];
extern int D_00214CF8[];
extern int D_00214D00[];
extern int D_00214D08[];
extern char *D_00214D10[];
extern int D_00214D20[];

extern long long func_0A70B0(void);
extern void func_0B5088(void *value);
extern void func_0B51E8(void *value);
extern int func_0B5E08(int index);
extern int func_0A95F8(void *text);
extern void func_01B4D8(void);

void func_0B5308(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A70B0()) {
        func_0B5088(0);
        return;
    }
    if (D_00343368[slot].text != text) {
        func_0B51E8(0);
        D_00343368[slot].text = D_00214D10[slot];
        if (D_00214D08[slot] == 0) {
            D_00214D00[slot] = D_00214CF8[slot];
            D_00214D08[slot] = 1;
            D_00214CF0[slot] = state;
            D_00214D10[slot] = text;
            func_0B5E08(6);
            D_00214D20[slot] = func_0A95F8(D_00214D10[slot]);
        }
        D_00343368[slot].text = D_00214D10[slot];
    }
    if (D_00214CE8[slot] == 0)
        func_01B4D8();
    D_00214CE8[slot] = 2;
}
