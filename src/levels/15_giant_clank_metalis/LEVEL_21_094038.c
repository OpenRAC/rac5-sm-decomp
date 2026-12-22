/* RAC5 role
 * Symbol: func_094038
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_0F1280 looks the text up by id, func_093E60 lays the slot
 *   out, and func_13ABD8 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x094038; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x094038 */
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

extern Settings *D_00148C2C;
extern char *D_00150F58[];
extern int D_00150F50[];
extern int D_00150F38[];
extern int D_00150F40[];
extern int D_00150F88[];
extern unsigned char D_00150F78[];
extern unsigned char D_00150F80[];
extern Line D_0023FB90[];
extern Fade D_0023FCA0[];

extern int func_094018(void);
extern char *func_0F1280(int key);
extern unsigned int strlen(const char *s);
extern void func_093E60(int i);
extern int func_096530(int index);
extern void func_13ABD8(char *voice);

int func_094038(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_00148C2C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_094018() != 0) {
        text = func_0F1280(id);
        D_00150F58[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_00150F50[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_00150F50[slot] = frames;
        }
        D_00150F88[slot] = id;
        D_0023FB90[slot].flags_20 |= 3;
        D_00150F78[slot] = 1;
        D_00150F80[slot] = 1;
        D_00150F40[slot] = D_00150F38[slot];
        func_093E60(slot);
        D_0023FCA0[slot].b_0C = 0;
        D_0023FCA0[slot].w_00 = 0;
        D_0023FCA0[slot].f_04 = 1.0f;
        D_0023FCA0[slot].f_08 = 0.1f;
        if (D_00150F78[slot] != 0) {
            D_00150F78[slot] = 0;
            func_096530(3);
        }
    }
    if (voice != 0 && D_00148C2C->helpVoice_14 != 0) {
        func_13ABD8(voice);
    }
    return 1;
}
