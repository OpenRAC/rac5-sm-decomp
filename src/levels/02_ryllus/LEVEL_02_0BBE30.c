/* RAC5 role
 * Symbol: func_0BBE30
 * Name: ShowSlotText
 * Kind: inferred
 * Subsystem: HUD / Text slots
 * Confidence: medium
 * Behavior: Shows a text in one display slot. When func_0ADC40 reports that
 *   both handle words are set, it closes the slot with func_0BBBB0 instead.
 *   When the text differs from the one on display, it resets the slot, and on
 *   first use it saves the old state, stores the new state and text, plays
 *   global sound 6 and records the pixel length of the text; the text pointer
 *   is then copied to the slot record. Finally the slot state becomes 2, and a
 *   timer is restarted with func_01C0D0 if the slot was idle.
 * Evidence: func_0B0188 is the accepted font string length function and
 *   func_0BC930 plays an indexed global sound. The two coordinates and the
 *   last two arguments passed by its callers are not read here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BBE30; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BBE30 */
typedef struct {
    char pad00[0x14];
    char *text;
    char pad18[0x3C];
} Record;

extern Record D_0033F9E8[];
extern int D_00211628[];
extern int D_00211630[];
extern int D_00211638[];
extern int D_00211640[];
extern int D_00211648[];
extern char *D_00211650[];
extern int D_00211660[];

extern long long func_0ADC40(void);
extern void func_0BBBB0(void *value);
extern void func_0BBD10(void *value);
extern int func_0BC930(int index);
extern int func_0B0188(void *text);
extern void func_01C0D0(void);

void func_0BBE30(int slot, int state, int x, int y, char *text, void *unused1, void *unused2)
{
    if (func_0ADC40()) {
        func_0BBBB0(0);
        return;
    }
    if (D_0033F9E8[slot].text != text) {
        func_0BBD10(0);
        D_0033F9E8[slot].text = D_00211650[slot];
        if (D_00211648[slot] == 0) {
            D_00211640[slot] = D_00211638[slot];
            D_00211648[slot] = 1;
            D_00211630[slot] = state;
            D_00211650[slot] = text;
            func_0BC930(6);
            D_00211660[slot] = func_0B0188(D_00211650[slot]);
        }
        D_0033F9E8[slot].text = D_00211650[slot];
    }
    if (D_00211628[slot] == 0)
        func_01C0D0();
    D_00211628[slot] = 2;
}
