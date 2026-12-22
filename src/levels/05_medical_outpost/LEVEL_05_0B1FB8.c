/* RAC5 role
 * Symbol: func_0B1FB8
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_12DD30 looks the text up by id, func_0B1B40 lays the slot
 *   out, and func_17B930 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B1FB8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B1FB8 */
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

extern Settings *D_001E332C;
extern char *D_001EB658[];
extern int D_001EB650[];
extern int D_001EB638[];
extern int D_001EB640[];
extern int D_001EB688[];
extern unsigned char D_001EB678[];
extern unsigned char D_001EB680[];
extern Line D_00313A10[];
extern Fade D_00313B20[];

extern int func_0B1CF8(void);
extern char *func_12DD30(int key);
extern unsigned int strlen(const char *s);
extern void func_0B1B40(int i);
extern int func_0B45C8(int index);
extern void func_17B930(char *voice);

int func_0B1FB8(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_001E332C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0B1CF8() != 0) {
        text = func_12DD30(id);
        D_001EB658[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_001EB650[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_001EB650[slot] = frames;
        }
        D_001EB688[slot] = id;
        D_00313A10[slot].flags_20 |= 3;
        D_001EB678[slot] = 1;
        D_001EB680[slot] = 1;
        D_001EB640[slot] = D_001EB638[slot];
        func_0B1B40(slot);
        D_00313B20[slot].b_0C = 0;
        D_00313B20[slot].w_00 = 0;
        D_00313B20[slot].f_04 = 1.0f;
        D_00313B20[slot].f_08 = 0.1f;
        if (D_001EB678[slot] != 0) {
            D_001EB678[slot] = 0;
            func_0B45C8(3);
        }
    }
    if (voice != 0 && D_001E332C->helpVoice_14 != 0) {
        func_17B930(voice);
    }
    return 1;
}
