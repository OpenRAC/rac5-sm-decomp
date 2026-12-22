/* RAC5 role
 * Symbol: func_0BE7D0
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_1438F0 looks the text up by id, func_0BE358 lays the slot
 *   out, and func_1AD620 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BE7D0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BE7D0 */
typedef struct {
    char pad_0000[0x10];
    int helpText_10;
    int helpVoice_14;
    char pad_0018[0x1960 - 0x18];
    unsigned char shown_1960[1];
} Settings;

typedef struct {
    char pad_00[0x20];
    int flags_20;
    char pad_24[0x54 - 0x24];
} Line;

typedef struct {
    int w_00;
    float f_04;
    float f_08;
    unsigned char b_0C;
    char pad_0D[3];
} Fade;

extern Settings *D_0023CB2C;
extern char *D_00245198[];
extern int D_00245190[];
extern int D_00245178[];
extern int D_00245180[];
extern int D_002451C8[];
extern unsigned char D_002451B8[];
extern unsigned char D_002451C0[];
extern Line D_00376DD0[];
extern Fade D_00376EE0[];

extern int func_0BE510(void);
extern char *func_1438F0(int key);
extern unsigned int strlen(const char *s);
extern void func_0BE358(int i);
extern int func_0C0F10(int index);
extern void func_1AD620(char *voice);

int func_0BE7D0(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_0023CB2C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0BE510() != 0) {
        text = func_1438F0(id);
        D_00245198[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_00245190[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_00245190[slot] = frames;
        }
        D_002451C8[slot] = id;
        D_00376DD0[slot].flags_20 |= 3;
        D_002451B8[slot] = 1;
        D_002451C0[slot] = 1;
        D_00245180[slot] = D_00245178[slot];
        func_0BE358(slot);
        D_00376EE0[slot].b_0C = 0;
        D_00376EE0[slot].w_00 = 0;
        D_00376EE0[slot].f_04 = 1.0f;
        D_00376EE0[slot].f_08 = 0.1f;
        if (D_002451B8[slot] != 0) {
            D_002451B8[slot] = 0;
            func_0C0F10(3);
        }
    }
    if (voice != 0 && D_0023CB2C->helpVoice_14 != 0) {
        func_1AD620(voice);
    }
    return 1;
}
