/* RAC5 role
 * Symbol: func_0AD270
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_127EB8 looks the text up by id, func_0ACDF8 lays the slot
 *   out, and func_16DD68 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0AD270; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0AD270 */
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

extern Settings *D_001C4C2C;
extern char *D_001CCF58[];
extern int D_001CCF50[];
extern int D_001CCF38[];
extern int D_001CCF40[];
extern int D_001CCF88[];
extern unsigned char D_001CCF78[];
extern unsigned char D_001CCF80[];
extern Line D_002F3A10[];
extern Fade D_002F3B20[];

extern int func_0ACFB0(void);
extern char *func_127EB8(int key);
extern unsigned int strlen(const char *s);
extern void func_0ACDF8(int i);
extern int func_0AF8B0(int index);
extern void func_16DD68(char *voice);

int func_0AD270(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_001C4C2C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0ACFB0() != 0) {
        text = func_127EB8(id);
        D_001CCF58[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_001CCF50[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_001CCF50[slot] = frames;
        }
        D_001CCF88[slot] = id;
        D_002F3A10[slot].flags_20 |= 3;
        D_001CCF78[slot] = 1;
        D_001CCF80[slot] = 1;
        D_001CCF40[slot] = D_001CCF38[slot];
        func_0ACDF8(slot);
        D_002F3B20[slot].b_0C = 0;
        D_002F3B20[slot].w_00 = 0;
        D_002F3B20[slot].f_04 = 1.0f;
        D_002F3B20[slot].f_08 = 0.1f;
        if (D_001CCF78[slot] != 0) {
            D_001CCF78[slot] = 0;
            func_0AF8B0(3);
        }
    }
    if (voice != 0 && D_001C4C2C->helpVoice_14 != 0) {
        func_16DD68(voice);
    }
    return 1;
}
