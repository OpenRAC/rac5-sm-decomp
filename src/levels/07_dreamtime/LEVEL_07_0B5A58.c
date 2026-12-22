/* RAC5 role
 * Symbol: func_0B5A58
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_1353B8 looks the text up by id, func_0B55E0 lays the slot
 *   out, and func_196048 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0B5A58; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0B5A58 */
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

extern Settings *D_002082AC;
extern char *D_002105D8[];
extern int D_002105D0[];
extern int D_002105B8[];
extern int D_002105C0[];
extern int D_00210608[];
extern unsigned char D_002105F8[];
extern unsigned char D_00210600[];
extern Line D_0033D450[];
extern Fade D_0033D560[];

extern int func_0B5798(void);
extern char *func_1353B8(int key);
extern unsigned int strlen(const char *s);
extern void func_0B55E0(int i);
extern int func_0B8080(int index);
extern void func_196048(char *voice);

int func_0B5A58(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_002082AC->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0B5798() != 0) {
        text = func_1353B8(id);
        D_002105D8[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_002105D0[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_002105D0[slot] = frames;
        }
        D_00210608[slot] = id;
        D_0033D450[slot].flags_20 |= 3;
        D_002105F8[slot] = 1;
        D_00210600[slot] = 1;
        D_002105C0[slot] = D_002105B8[slot];
        func_0B55E0(slot);
        D_0033D560[slot].b_0C = 0;
        D_0033D560[slot].w_00 = 0;
        D_0033D560[slot].f_04 = 1.0f;
        D_0033D560[slot].f_08 = 0.1f;
        if (D_002105F8[slot] != 0) {
            D_002105F8[slot] = 0;
            func_0B8080(3);
        }
    }
    if (voice != 0 && D_002082AC->helpVoice_14 != 0) {
        func_196048(voice);
    }
    return 1;
}
