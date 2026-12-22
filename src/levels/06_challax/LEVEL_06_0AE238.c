/* RAC5 role
 * Symbol: func_0AE238
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_128A88 looks the text up by id, func_0ADDC0 lays the slot
 *   out, and func_17BF60 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0AE238; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0AE238 */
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

extern Settings *D_001E2EAC;
extern char *D_001EB1D8[];
extern int D_001EB1D0[];
extern int D_001EB1B8[];
extern int D_001EB1C0[];
extern int D_001EB208[];
extern unsigned char D_001EB1F8[];
extern unsigned char D_001EB200[];
extern Line D_003148D0[];
extern Fade D_003149E0[];

extern int func_0ADF78(void);
extern char *func_128A88(int key);
extern unsigned int strlen(const char *s);
extern void func_0ADDC0(int i);
extern int func_0B0848(int index);
extern void func_17BF60(char *voice);

int func_0AE238(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_001E2EAC->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0ADF78() != 0) {
        text = func_128A88(id);
        D_001EB1D8[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_001EB1D0[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_001EB1D0[slot] = frames;
        }
        D_001EB208[slot] = id;
        D_003148D0[slot].flags_20 |= 3;
        D_001EB1F8[slot] = 1;
        D_001EB200[slot] = 1;
        D_001EB1C0[slot] = D_001EB1B8[slot];
        func_0ADDC0(slot);
        D_003149E0[slot].b_0C = 0;
        D_003149E0[slot].w_00 = 0;
        D_003149E0[slot].f_04 = 1.0f;
        D_003149E0[slot].f_08 = 0.1f;
        if (D_001EB1F8[slot] != 0) {
            D_001EB1F8[slot] = 0;
            func_0B0848(3);
        }
    }
    if (voice != 0 && D_001E2EAC->helpVoice_14 != 0) {
        func_17BF60(voice);
    }
    return 1;
}
