/* RAC5 role
 * Symbol: func_08EA98
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_080300 reports that
 *   both handle words are set, it closes the slot with func_08E818 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_017B98 if the slot was idle.
 * Evidence: func_082660 is the accepted font string length function and
 *   func_08F6B0 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08EA98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08EA98 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00199C68[];
extern int D_0010CDC8[];
extern int D_0010CDD0[];
extern int D_0010CDD8[];
extern int D_0010CDE0[];
extern int D_0010CDE8[];
extern char *D_0010CDF0[];
extern int D_0010CE00[];

extern long long func_080300(void);
extern void func_08E818(void *value);
extern void func_08E978(void *value);
extern int func_08F6B0(int index);
extern int func_082660(void *text);
extern void func_017B98(void);

void func_08EA98(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_080300()) {
        func_08E818(0);
        return;
    }
    if (D_00199C68[slot].text != text) {
        func_08E978(0);
        D_00199C68[slot].text = D_0010CDF0[slot];
        if (D_0010CDE8[slot] == 0) {
            D_0010CDE0[slot] = D_0010CDD8[slot];
            D_0010CDE8[slot] = 1;
            D_0010CDD0[slot] = state;
            D_0010CDF0[slot] = text;
            func_08F6B0(6);
            D_0010CE00[slot] = func_082660(D_0010CDF0[slot]);
        }
        D_00199C68[slot].text = D_0010CDF0[slot];
    }
    if (D_0010CDC8[slot] == 0)
        func_017B98();
    D_0010CDC8[slot] = 2;
}
