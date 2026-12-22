/* RAC5 role
 * Symbol: func_0A1DD0
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0A1DB8 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_109888 looks up a string by key and func_0A4570 plays a
 *   global sound by index. The slot tables around D_0015B638 are indexed by
 *   the same slot number. The purpose of D_0015B638 and D_0015B640 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0A1DD0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0A1DD0 */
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

extern char *D_0015332C;
extern char D_0027D840[][0x400];
extern char *D_0015B658[];
extern int D_0015B650[];
extern int D_0015B688[];
extern unsigned char D_0015B678[];
extern int D_0015B638[];
extern int D_0015B640[];
extern unsigned char D_0015B680[];
extern Panel D_0027D710[];
extern Fade D_0027D820[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0A1DB8(void);
extern char *func_109888(int key);
extern void func_0A1C00(int slot);
extern int func_0A4570(int index);

static __inline__ void StartFade(int slot)
{
    D_0027D820[slot].w = 0;
    D_0027D820[slot].x = 0.0f;
    D_0027D820[slot].y = 1.0f;
    D_0027D820[slot].z = 0.1f;
}
int func_0A1DD0(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_0015332C - (id - 0x1960);
    if (func_0A1DB8() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_109888(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_0027D840[slot], fmt, name);
    D_0015B658[slot] = D_0027D840[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_0015B650[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_0015B650[slot] = time;
    }
    if (D_0015B688[slot] != id) {
        D_0015B688[slot] = id;
        D_0015B678[slot] = 1;
    }
    D_0027D710[slot].flags |= 3;
    D_0015B680[slot] = 1;
    D_0015B640[slot] = D_0015B638[slot];
    func_0A1C00(slot);
    StartFade(slot);
    if (D_0015B678[slot] != 0) {
        D_0015B678[slot] = 0;
        func_0A4570(3);
    }
    return 1;
}
