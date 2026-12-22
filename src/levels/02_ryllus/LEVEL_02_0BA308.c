/* RAC5 role
 * Symbol: func_0BA308
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_138768 looks the text up by id, func_0B9E90 lays the slot
 *   out, and func_1A5DC8 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BA308; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BA308 */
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

extern Settings *D_00208C2C;
extern char *D_00211298[];
extern int D_00211290[];
extern int D_00211278[];
extern int D_00211280[];
extern int D_002112C8[];
extern unsigned char D_002112B8[];
extern unsigned char D_002112C0[];
extern Line D_0033F050[];
extern Fade D_0033F160[];

extern int func_0BA048(void);
extern char *func_138768(int key);
extern unsigned int strlen(const char *s);
extern void func_0B9E90(int i);
extern int func_0BC930(int index);
extern void func_1A5DC8(char *voice);

int func_0BA308(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_00208C2C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0BA048() != 0) {
        text = func_138768(id);
        D_00211298[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_00211290[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_00211290[slot] = frames;
        }
        D_002112C8[slot] = id;
        D_0033F050[slot].flags_20 |= 3;
        D_002112B8[slot] = 1;
        D_002112C0[slot] = 1;
        D_00211280[slot] = D_00211278[slot];
        func_0B9E90(slot);
        D_0033F160[slot].b_0C = 0;
        D_0033F160[slot].w_00 = 0;
        D_0033F160[slot].f_04 = 1.0f;
        D_0033F160[slot].f_08 = 0.1f;
        if (D_002112B8[slot] != 0) {
            D_002112B8[slot] = 0;
            func_0BC930(3);
        }
    }
    if (voice != 0 && D_00208C2C->helpVoice_14 != 0) {
        func_1A5DC8(voice);
    }
    return 1;
}
