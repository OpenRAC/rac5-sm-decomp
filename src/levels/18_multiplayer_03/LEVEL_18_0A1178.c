/* RAC5 role
 * Symbol: func_0A1178
 * Name: QueueSlotVoiceMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Returns 0 when the shown flag of this slot and text key is
 *   already set, and otherwise sets it. When func_0A1150 allows it, the text
 *   for the key is looked up and stored with a display time, which is derived
 *   from the text length when the given time is -1. The slot is then marked
 *   for display, its fade record is reset and sound 3 is played. A voice line
 *   is started when one is given and the setting at offset 0x14 of D_001A2F34
 *   is on; the function then returns 1.
 * Evidence: func_10DEE8 looks up a string by key, func_0A40A8 plays a global
 *   sound by index and func_1590B8 formats a track name and checks ATRAC
 *   playback. The purpose of D_001AB778 and D_001AB780 is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A1178; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A1178 */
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

extern unsigned char D_002762E0[][0x200];
extern char *D_001AB798[];
extern int D_001AB790[];
extern int D_001AB7C8[];
extern unsigned char D_001AB7B8[];
extern int D_001AB778[];
extern int D_001AB780[];
extern unsigned char D_001AB7C0[];
extern Panel D_002761D0[];
extern Fade D_002766E0[];
extern Settings *D_001A2F34;

extern unsigned int strlen(const char *s);
extern int func_0A1150(void);
extern char *func_10DEE8(int key);
extern void func_0A0F50(int slot);
extern int func_0A40A8(int index);
extern void func_1590B8(int arg);

static __inline__ void StartFade(int slot)
{
    D_002766E0[slot].w = 0;
    D_002766E0[slot].x = 0.0f;
    D_002766E0[slot].y = 1.0f;
    D_002766E0[slot].z = 0.1f;
}

int func_0A1178(int slot, int voice, int key, unsigned int time)
{
    unsigned char *flag;
    char *text;
    unsigned int t;

    flag = &D_002762E0[slot][-key];
    if (*flag != 0) {
        return 0;
    }
    *flag = 1;
    if (func_0A1150() != 0) {
        text = func_10DEE8(key);
        D_001AB798[slot] = text;
        if (time == 0xFFFFFFFF) {
            t = strlen(text) / 5 * 30;
            D_001AB790[slot] = (int)((float)t * 0.016667f * 30.0f);
        } else {
            D_001AB790[slot] = time;
        }
        D_001AB7C8[slot] = key;
        D_001AB7B8[slot] = 1;
        D_002761D0[slot].flags |= 3;
        D_001AB7C0[slot] = 1;
        D_001AB780[slot] = D_001AB778[slot];
        func_0A0F50(slot);
        StartFade(slot);
        if (D_001AB7B8[slot] != 0) {
            D_001AB7B8[slot] = 0;
            func_0A40A8(3);
        }
    }
    if (voice != 0) {
        if (D_001A2F34->voice != 0) {
            func_1590B8(voice);
        }
    }
    return 1;
}
