/* RAC5 role
 * Symbol: func_0B27D0
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0A45E0 reports that
 *   both handle words are set, it closes the slot with func_0B2550 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01AB60 if the slot was idle.
 * Evidence: func_0A6B28 is the accepted font string length function and
 *   func_0B32D0 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0B27D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0B27D0 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_0030FC68[];
extern int D_001E6468[];
extern int D_001E6470[];
extern int D_001E6478[];
extern int D_001E6480[];
extern int D_001E6488[];
extern char *D_001E6490[];
extern int D_001E64A0[];

extern long long func_0A45E0(void);
extern void func_0B2550(void *value);
extern void func_0B26B0(void *value);
extern int func_0B32D0(int index);
extern int func_0A6B28(void *text);
extern void func_01AB60(void);

void func_0B27D0(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0A45E0()) {
        func_0B2550(0);
        return;
    }
    if (D_0030FC68[slot].text != text) {
        func_0B26B0(0);
        D_0030FC68[slot].text = D_001E6490[slot];
        if (D_001E6488[slot] == 0) {
            D_001E6480[slot] = D_001E6478[slot];
            D_001E6488[slot] = 1;
            D_001E6470[slot] = state;
            D_001E6490[slot] = text;
            func_0B32D0(6);
            D_001E64A0[slot] = func_0A6B28(D_001E6490[slot]);
        }
        D_0030FC68[slot].text = D_001E6490[slot];
    }
    if (D_001E6468[slot] == 0)
        func_01AB60();
    D_001E6468[slot] = 2;
}
