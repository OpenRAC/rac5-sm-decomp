/* RAC5 role
 * Symbol: func_0C02F8
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0B1C28 reports that
 *   both handle words are set, it closes the slot with func_0C0078 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01C0E8 if the slot was idle.
 * Evidence: func_0B41B0 is the accepted font string length function and
 *   func_0C0F10 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0C02F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0C02F8 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_00377768[];
extern int D_00245528[];
extern int D_00245530[];
extern int D_00245538[];
extern int D_00245540[];
extern int D_00245548[];
extern char *D_00245550[];
extern int D_00245560[];

extern long long func_0B1C28(void);
extern void func_0C0078(void *value);
extern void func_0C01D8(void *value);
extern int func_0C0F10(int index);
extern int func_0B41B0(void *text);
extern void func_01C0E8(void);

void func_0C02F8(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0B1C28()) {
        func_0C0078(0);
        return;
    }
    if (D_00377768[slot].text != text) {
        func_0C01D8(0);
        D_00377768[slot].text = D_00245550[slot];
        if (D_00245548[slot] == 0) {
            D_00245540[slot] = D_00245538[slot];
            D_00245548[slot] = 1;
            D_00245530[slot] = state;
            D_00245550[slot] = text;
            func_0C0F10(6);
            D_00245560[slot] = func_0B41B0(D_00245550[slot]);
        }
        D_00377768[slot].text = D_00245550[slot];
    }
    if (D_00245528[slot] == 0)
        func_01C0E8();
    D_00245528[slot] = 2;
}
