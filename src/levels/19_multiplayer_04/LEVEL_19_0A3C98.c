/* RAC5 role
 * Symbol: func_0A3C98
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_095498 reports that
 *   both handle words are set, it closes the slot with func_0A3A18 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_019AE0 if the slot was idle.
 * Evidence: func_0977F8 is the accepted font string length function and
 *   func_0A4928 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A3C98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A3C98 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_002765A8[];
extern int D_001AB868[];
extern int D_001AB870[];
extern int D_001AB878[];
extern int D_001AB880[];
extern int D_001AB888[];
extern char *D_001AB890[];
extern int D_001AB8A0[];

extern long long func_095498(void);
extern void func_0A3A18(void *value);
extern void func_0A3B78(void *value);
extern int func_0A4928(int index);
extern int func_0977F8(void *text);
extern void func_019AE0(void);

void func_0A3C98(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_095498()) {
        func_0A3A18(0);
        return;
    }
    if (D_002765A8[slot].text != text) {
        func_0A3B78(0);
        D_002765A8[slot].text = D_001AB890[slot];
        if (D_001AB888[slot] == 0) {
            D_001AB880[slot] = D_001AB878[slot];
            D_001AB888[slot] = 1;
            D_001AB870[slot] = state;
            D_001AB890[slot] = text;
            func_0A4928(6);
            D_001AB8A0[slot] = func_0977F8(D_001AB890[slot]);
        }
        D_002765A8[slot].text = D_001AB890[slot];
    }
    if (D_001AB868[slot] == 0)
        func_019AE0();
    D_001AB868[slot] = 2;
}
