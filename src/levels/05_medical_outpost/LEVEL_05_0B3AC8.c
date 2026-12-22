/* RAC5 role
 * Symbol: func_0B3AC8
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A58F0 reports that
 *   both handle words are set, it closes the slot with func_0B3848 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01AD08 if the slot was idle.
 * Evidence: func_0A7E38 is the accepted font string length function and
 *   func_0B45C8 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B3AC8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B3AC8 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_003143A8[];
extern int D_001EB9E8[];
extern int D_001EB9F0[];
extern int D_001EB9F8[];
extern int D_001EBA00[];
extern int D_001EBA08[];
extern char *D_001EBA10[];
extern int D_001EBA20[];

extern long long func_0A58F0(void);
extern void func_0B3848(void *value);
extern void func_0B39A8(void *value);
extern int func_0B45C8(int index);
extern int func_0A7E38(void *text);
extern void func_01AD08(void);

void func_0B3AC8(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A58F0()) {
        func_0B3848(0);
        return;
    }
    if (D_003143A8[slot].text != text) {
        func_0B39A8(0);
        D_003143A8[slot].text = D_001EBA10[slot];
        if (D_001EBA08[slot] == 0) {
            D_001EBA00[slot] = D_001EB9F8[slot];
            D_001EBA08[slot] = 1;
            D_001EB9F0[slot] = state;
            D_001EBA10[slot] = text;
            func_0B45C8(6);
            D_001EBA20[slot] = func_0A7E38(D_001EBA10[slot]);
        }
        D_003143A8[slot].text = D_001EBA10[slot];
    }
    if (D_001EB9E8[slot] == 0)
        func_01AD08();
    D_001EB9E8[slot] = 2;
}
