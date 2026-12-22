/* RAC5 role
 * Symbol: func_0B37E0
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_130780 looks the text up by id, func_0B3368 lays the slot
 *   out, and func_189448 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B37E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B37E0 */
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

extern Settings *D_0020C62C;
extern char *D_00214958[];
extern int D_00214950[];
extern int D_00214938[];
extern int D_00214940[];
extern int D_00214988[];
extern unsigned char D_00214978[];
extern unsigned char D_00214980[];
extern Line D_003429D0[];
extern Fade D_00342AE0[];

extern int func_0B3520(void);
extern char *func_130780(int key);
extern unsigned int strlen(const char *s);
extern void func_0B3368(int i);
extern int func_0B5E08(int index);
extern void func_189448(char *voice);

int func_0B37E0(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_0020C62C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0B3520() != 0) {
        text = func_130780(id);
        D_00214958[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_00214950[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_00214950[slot] = frames;
        }
        D_00214988[slot] = id;
        D_003429D0[slot].flags_20 |= 3;
        D_00214978[slot] = 1;
        D_00214980[slot] = 1;
        D_00214940[slot] = D_00214938[slot];
        func_0B3368(slot);
        D_00342AE0[slot].b_0C = 0;
        D_00342AE0[slot].w_00 = 0;
        D_00342AE0[slot].f_04 = 1.0f;
        D_00342AE0[slot].f_08 = 0.1f;
        if (D_00214978[slot] != 0) {
            D_00214978[slot] = 0;
            func_0B5E08(3);
        }
    }
    if (voice != 0 && D_0020C62C->helpVoice_14 != 0) {
        func_189448(voice);
    }
    return 1;
}
