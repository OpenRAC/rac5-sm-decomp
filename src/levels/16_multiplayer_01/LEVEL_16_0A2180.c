/* RAC5 role
 * Symbol: func_0A2180
 * Name: QueueSlotVoiceMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Returns 0 when the shown flag of this slot and text key is
 *   already set, and otherwise sets it. When func_0A2158 allows it, the text
 *   for the key is looked up and stored with a display time, which is derived
 *   from the text length when the given time is -1. The slot is then marked
 *   for display, its fade record is reset and sound 3 is played. A voice line
 *   is started when one is given and the setting at offset 0x14 of D_001A1AB4
 *   is on; the function then returns 1.
 * Evidence: func_10F238 looks up a string by key, func_0A50B0 plays a global
 *   sound by index and func_15A7B0 formats a track name and checks ATRAC
 *   playback. The purpose of D_001AA2F8 and D_001AA300 is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A2180; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A2180 */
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

extern unsigned char D_00275F60[][0x200];
extern char *D_001AA318[];
extern int D_001AA310[];
extern int D_001AA348[];
extern unsigned char D_001AA338[];
extern int D_001AA2F8[];
extern int D_001AA300[];
extern unsigned char D_001AA340[];
extern Panel D_00275E50[];
extern Fade D_00276360[];
extern Settings *D_001A1AB4;

extern unsigned int strlen(const char *s);
extern int func_0A2158(void);
extern char *func_10F238(int key);
extern void func_0A1F58(int slot);
extern int func_0A50B0(int index);
extern void func_15A7B0(int arg);

static __inline__ void StartFade(int slot)
{
    D_00276360[slot].w = 0;
    D_00276360[slot].x = 0.0f;
    D_00276360[slot].y = 1.0f;
    D_00276360[slot].z = 0.1f;
}

int func_0A2180(int slot, int voice, int key, unsigned int time)
{
    unsigned char *flag;
    char *text;
    unsigned int t;

    flag = &D_00275F60[slot][-key];
    if (*flag != 0) {
        return 0;
    }
    *flag = 1;
    if (func_0A2158() != 0) {
        text = func_10F238(key);
        D_001AA318[slot] = text;
        if (time == 0xFFFFFFFF) {
            t = strlen(text) / 5 * 30;
            D_001AA310[slot] = (int)((float)t * 0.016667f * 30.0f);
        } else {
            D_001AA310[slot] = time;
        }
        D_001AA348[slot] = key;
        D_001AA338[slot] = 1;
        D_00275E50[slot].flags |= 3;
        D_001AA340[slot] = 1;
        D_001AA300[slot] = D_001AA2F8[slot];
        func_0A1F58(slot);
        StartFade(slot);
        if (D_001AA338[slot] != 0) {
            D_001AA338[slot] = 0;
            func_0A50B0(3);
        }
    }
    if (voice != 0) {
        if (D_001A1AB4->voice != 0) {
            func_15A7B0(voice);
        }
    }
    return 1;
}
