/* RAC5 role
 * Symbol: func_0A3418
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_094C18 reports that
 *   both handle words are set, it closes the slot with func_0A3198 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019428 if the slot was idle.
 * Evidence: func_096F78 is the accepted font string length function and
 *   func_0A40A8 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A3418; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A3418 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_002767A8[];
extern int D_001ABB68[];
extern int D_001ABB70[];
extern int D_001ABB78[];
extern int D_001ABB80[];
extern int D_001ABB88[];
extern char *D_001ABB90[];
extern int D_001ABBA0[];

extern long long func_094C18(void);
extern void func_0A3198(void *value);
extern void func_0A32F8(void *value);
extern int func_0A40A8(int index);
extern int func_096F78(void *text);
extern void func_019428(void);

void func_0A3418(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_094C18()) {
        func_0A3198(0);
        return;
    }
    if (D_002767A8[slot].text != text) {
        func_0A32F8(0);
        D_002767A8[slot].text = D_001ABB90[slot];
        if (D_001ABB88[slot] == 0) {
            D_001ABB80[slot] = D_001ABB78[slot];
            D_001ABB88[slot] = 1;
            D_001ABB70[slot] = state;
            D_001ABB90[slot] = text;
            func_0A40A8(6);
            D_001ABBA0[slot] = func_096F78(D_001ABB90[slot]);
        }
        D_002767A8[slot].text = D_001ABB90[slot];
    }
    if (D_001ABB68[slot] == 0)
        func_019428();
    D_001ABB68[slot] = 2;
}
