/* RAC5 role
 * Symbol: func_0A2078
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_109888 looks the text up by id, func_0A1C00 lays the slot
 *   out, and func_12B3F8 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A2078; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A2078 */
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

extern Settings *D_0015332C;
extern char *D_0015B658[];
extern int D_0015B650[];
extern int D_0015B638[];
extern int D_0015B640[];
extern int D_0015B688[];
extern unsigned char D_0015B678[];
extern unsigned char D_0015B680[];
extern Line D_0027D710[];
extern Fade D_0027D820[];

extern int func_0A1DB8(void);
extern char *func_109888(int key);
extern unsigned int strlen(const char *s);
extern void func_0A1C00(int i);
extern int func_0A4570(int index);
extern void func_12B3F8(char *voice);

int func_0A2078(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_0015332C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0A1DB8() != 0) {
        text = func_109888(id);
        D_0015B658[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_0015B650[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_0015B650[slot] = frames;
        }
        D_0015B688[slot] = id;
        D_0027D710[slot].flags_20 |= 3;
        D_0015B678[slot] = 1;
        D_0015B680[slot] = 1;
        D_0015B640[slot] = D_0015B638[slot];
        func_0A1C00(slot);
        D_0027D820[slot].b_0C = 0;
        D_0027D820[slot].w_00 = 0;
        D_0027D820[slot].f_04 = 1.0f;
        D_0027D820[slot].f_08 = 0.1f;
        if (D_0015B678[slot] != 0) {
            D_0015B678[slot] = 0;
            func_0A4570(3);
        }
    }
    if (voice != 0 && D_0015332C->helpVoice_14 != 0) {
        func_12B3F8(voice);
    }
    return 1;
}
