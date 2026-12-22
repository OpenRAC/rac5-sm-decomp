/* RAC5 role
 * Symbol: func_0A19F8
 * Name: QueueSlotVoiceMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Returns 0 when the shown flag of this slot and text key is
 *   already set, and otherwise sets it. When func_0A19D0 allows it, the text
 *   for the key is looked up and stored with a display time, which is derived
 *   from the text length when the given time is -1. The slot is then marked
 *   for display, its fade record is reset and sound 3 is played. A voice line
 *   is started when one is given and the setting at offset 0x14 of D_001A2C34
 *   is on; the function then returns 1.
 * Evidence: func_10F8D8 looks up a string by key, func_0A4928 plays a global
 *   sound by index and func_153A10 formats a track name and checks ATRAC
 *   playback. The purpose of D_001AB478 and D_001AB480 is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0A19F8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0A19F8 */
typedef struct {
    char pad_00[0x20];
    unsigned int flags;
    char pad_24[0x30];
} Panel;

typedef struct {
    float x;
    float y;
    float z;
    unsigned char w;
    char pad_0D[3];
} Fade;

typedef struct {
    char pad_00[0x14];
    int voice;
} Settings;

extern unsigned char D_002760E0[][0x200];
extern char *D_001AB498[];
extern int D_001AB490[];
extern int D_001AB4C8[];
extern unsigned char D_001AB4B8[];
extern int D_001AB478[];
extern int D_001AB480[];
extern unsigned char D_001AB4C0[];
extern Panel D_00275FD0[];
extern Fade D_002764E0[];
extern Settings *D_001A2C34;

extern unsigned int strlen(const char *s);
extern int func_0A19D0(void);
extern char *func_10F8D8(int key);
extern void func_0A17D0(int slot);
extern int func_0A4928(int index);
extern void func_153A10(int arg);

static __inline__ void StartFade(int slot)
{
    D_002764E0[slot].w = 0;
    D_002764E0[slot].x = 0.0f;
    D_002764E0[slot].y = 1.0f;
    D_002764E0[slot].z = 0.1f;
}

int func_0A19F8(int slot, int voice, int key, unsigned int time)
{
    unsigned char *flag;
    char *text;
    unsigned int t;

    flag = &D_002760E0[slot][-key];
    if (*flag != 0) {
        return 0;
    }
    *flag = 1;
    if (func_0A19D0() != 0) {
        text = func_10F8D8(key);
        D_001AB498[slot] = text;
        if (time == 0xFFFFFFFF) {
            t = strlen(text) / 5 * 30;
            D_001AB490[slot] = (int)((float)t * 0.016667f * 30.0f);
        } else {
            D_001AB490[slot] = time;
        }
        D_001AB4C8[slot] = key;
        D_001AB4B8[slot] = 1;
        D_00275FD0[slot].flags |= 3;
        D_001AB4C0[slot] = 1;
        D_001AB480[slot] = D_001AB478[slot];
        func_0A17D0(slot);
        StartFade(slot);
        if (D_001AB4B8[slot] != 0) {
            D_001AB4B8[slot] = 0;
            func_0A4928(3);
        }
    }
    if (voice != 0) {
        if (D_001A2C34->voice != 0) {
            func_153A10(voice);
        }
    }
    return 1;
}
