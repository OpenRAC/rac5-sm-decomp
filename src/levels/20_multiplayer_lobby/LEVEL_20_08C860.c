/* RAC5 role
 * Symbol: func_08C860
 * Name: QueueSlotVoiceMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Returns 0 when the shown flag of this slot and text key is
 *   already set, and otherwise sets it. When func_08C838 allows it, the text
 *   for the key is looked up and stored with a display time, which is derived
 *   from the text length when the given time is -1. The slot is then marked
 *   for display, its fade record is reset and sound 3 is played. A voice line
 *   is started when one is given and the setting at offset 0x14 of D_00104194
 *   is on; the function then returns 1.
 * Evidence: func_0E2020 looks up a string by key, func_08F6B0 plays a global
 *   sound by index and func_0F7AA0 formats a track name and checks ATRAC
 *   playback. The purpose of D_0010C9D8 and D_0010C9E0 is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08C860; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08C860 */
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

extern unsigned char D_001997A0[][0x200];
extern char *D_0010C9F8[];
extern int D_0010C9F0[];
extern int D_0010CA28[];
extern unsigned char D_0010CA18[];
extern int D_0010C9D8[];
extern int D_0010C9E0[];
extern unsigned char D_0010CA20[];
extern Panel D_00199690[];
extern Fade D_00199BA0[];
extern Settings *D_00104194;

extern unsigned int strlen(const char *s);
extern int func_08C838(void);
extern char *func_0E2020(int key);
extern void func_08C638(int slot);
extern int func_08F6B0(int index);
extern void func_0F7AA0(int arg);

static __inline__ void StartFade(int slot)
{
    D_00199BA0[slot].w = 0;
    D_00199BA0[slot].x = 0.0f;
    D_00199BA0[slot].y = 1.0f;
    D_00199BA0[slot].z = 0.1f;
}

int func_08C860(int slot, int voice, int key, unsigned int time)
{
    unsigned char *flag;
    char *text;
    unsigned int t;

    flag = &D_001997A0[slot][-key];
    if (*flag != 0) {
        return 0;
    }
    *flag = 1;
    if (func_08C838() != 0) {
        text = func_0E2020(key);
        D_0010C9F8[slot] = text;
        if (time == 0xFFFFFFFF) {
            t = strlen(text) / 5 * 30;
            D_0010C9F0[slot] = (int)((float)t * 0.016667f * 30.0f);
        } else {
            D_0010C9F0[slot] = time;
        }
        D_0010CA28[slot] = key;
        D_0010CA18[slot] = 1;
        D_00199690[slot].flags |= 3;
        D_0010CA20[slot] = 1;
        D_0010C9E0[slot] = D_0010C9D8[slot];
        func_08C638(slot);
        StartFade(slot);
        if (D_0010CA18[slot] != 0) {
            D_0010CA18[slot] = 0;
            func_08F6B0(3);
        }
    }
    if (voice != 0) {
        if (D_00104194->voice != 0) {
            func_0F7AA0(voice);
        }
    }
    return 1;
}
