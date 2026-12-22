/* RAC5 role
 * Symbol: func_0B90E8
 * Name: ShowHelpMessageOnce
 * Kind: descriptive
 * Subsystem: HUD / Help messages
 * Confidence: high
 * Behavior: Shows a help message the first time its id is requested. Returns
 *   0 when the id is already marked as shown. Otherwise it marks the id, fills
 *   the message slot with the text and a display time taken from the argument
 *   or from the text length, plays a sound, starts the spoken version when one
 *   is given and returns 1. Text and voice depend on two separate settings.
 * Evidence: func_13E838 looks the text up by id, func_0B8C70 lays the slot
 *   out, and func_196AB8 builds a language file name from the voice name and
 *   checks the ATRAC stream. A caller passes the name ht_snipermine_purchase.
 *   The time formula treats five characters as one unit.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B90E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B90E8 */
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

extern Settings *D_0020D12C;
extern char *D_00215798[];
extern int D_00215790[];
extern int D_00215778[];
extern int D_00215780[];
extern int D_002157C8[];
extern unsigned char D_002157B8[];
extern unsigned char D_002157C0[];
extern Line D_00342350[];
extern Fade D_00342460[];

extern int func_0B8E28(void);
extern char *func_13E838(int key);
extern unsigned int strlen(const char *s);
extern void func_0B8C70(int i);
extern int func_0BB828(int index);
extern void func_196AB8(char *voice);

int func_0B90E8(int slot, char *voice, int id, unsigned int frames)
{
    unsigned char *shown;
    char *text;
    unsigned int n;

    shown = &D_0020D12C->shown_1960[-id];
    if (*shown != 0) {
        return 0;
    }
    *shown = 1;
    if (func_0B8E28() != 0) {
        text = func_13E838(id);
        D_00215798[slot] = text;
        if (frames == 0xFFFFFFFF) {
            n = strlen(text);
            D_00215790[slot] = (int)((float)(n / 5 * 30) * 0.016667f * 30.0f);
        } else {
            D_00215790[slot] = frames;
        }
        D_002157C8[slot] = id;
        D_00342350[slot].flags_20 |= 3;
        D_002157B8[slot] = 1;
        D_002157C0[slot] = 1;
        D_00215780[slot] = D_00215778[slot];
        func_0B8C70(slot);
        D_00342460[slot].b_0C = 0;
        D_00342460[slot].w_00 = 0;
        D_00342460[slot].f_04 = 1.0f;
        D_00342460[slot].f_08 = 0.1f;
        if (D_002157B8[slot] != 0) {
            D_002157B8[slot] = 0;
            func_0BB828(3);
        }
    }
    if (voice != 0 && D_0020D12C->helpVoice_14 != 0) {
        func_196AB8(voice);
    }
    return 1;
}
