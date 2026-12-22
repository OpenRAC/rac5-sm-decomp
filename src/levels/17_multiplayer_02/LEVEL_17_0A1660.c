/* RAC5 role
 * Symbol: func_0A1660
 * Name: QueueSlotVoiceMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Returns 0 when the shown flag of this slot and text key is
 *   already set, and otherwise sets it. When func_0A1638 allows it, the text
 *   for the key is looked up and stored with a display time, which is derived
 *   from the text length when the given time is -1. The slot is then marked
 *   for display, its fade record is reset and sound 3 is played. A voice line
 *   is started when one is given and the setting at offset 0x14 of D_001950B4
 *   is on; the function then returns 1.
 * Evidence: func_10E7B0 looks up a string by key, func_0A4590 plays a global
 *   sound by index and func_154520 formats a track name and checks ATRAC
 *   playback. The purpose of D_0019D8F8 and D_0019D900 is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A1660; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A1660 */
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

extern unsigned char D_00267260[][0x200];
extern char *D_0019D918[];
extern int D_0019D910[];
extern int D_0019D948[];
extern unsigned char D_0019D938[];
extern int D_0019D8F8[];
extern int D_0019D900[];
extern unsigned char D_0019D940[];
extern Panel D_00267150[];
extern Fade D_00267660[];
extern Settings *D_001950B4;

extern unsigned int strlen(const char *s);
extern int func_0A1638(void);
extern char *func_10E7B0(int key);
extern void func_0A1438(int slot);
extern int func_0A4590(int index);
extern void func_154520(int arg);

static __inline__ void StartFade(int slot)
{
    D_00267660[slot].w = 0;
    D_00267660[slot].x = 0.0f;
    D_00267660[slot].y = 1.0f;
    D_00267660[slot].z = 0.1f;
}

int func_0A1660(int slot, int voice, int key, unsigned int time)
{
    unsigned char *flag;
    char *text;
    unsigned int t;

    flag = &D_00267260[slot][-key];
    if (*flag != 0) {
        return 0;
    }
    *flag = 1;
    if (func_0A1638() != 0) {
        text = func_10E7B0(key);
        D_0019D918[slot] = text;
        if (time == 0xFFFFFFFF) {
            t = strlen(text) / 5 * 30;
            D_0019D910[slot] = (int)((float)t * 0.016667f * 30.0f);
        } else {
            D_0019D910[slot] = time;
        }
        D_0019D948[slot] = key;
        D_0019D938[slot] = 1;
        D_00267150[slot].flags |= 3;
        D_0019D940[slot] = 1;
        D_0019D900[slot] = D_0019D8F8[slot];
        func_0A1438(slot);
        StartFade(slot);
        if (D_0019D938[slot] != 0) {
            D_0019D938[slot] = 0;
            func_0A4590(3);
        }
    }
    if (voice != 0) {
        if (D_001950B4->voice != 0) {
            func_154520(voice);
        }
    }
    return 1;
}
