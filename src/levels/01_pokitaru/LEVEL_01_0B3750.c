/* RAC5 role
 * Symbol: func_0B3750
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0B3738 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_1323B8 looks up a string by key and func_0B6020 plays a
 *   global sound by index. The slot tables around D_001FC2B8 are indexed by
 *   the same slot number. The purpose of D_001FC2B8 and D_001FC2C0 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0B3750; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0B3750 */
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

extern char *D_001F3FAC;
extern char D_00327C80[][0x400];
extern char *D_001FC2D8[];
extern int D_001FC2D0[];
extern int D_001FC308[];
extern unsigned char D_001FC2F8[];
extern int D_001FC2B8[];
extern int D_001FC2C0[];
extern unsigned char D_001FC300[];
extern Panel D_00327B50[];
extern Fade D_00327C60[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B3738(void);
extern char *func_1323B8(int key);
extern void func_0B3580(int slot);
extern int func_0B6020(int index);

static __inline__ void StartFade(int slot)
{
    D_00327C60[slot].w = 0;
    D_00327C60[slot].x = 0.0f;
    D_00327C60[slot].y = 1.0f;
    D_00327C60[slot].z = 0.1f;
}
int func_0B3750(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_001F3FAC - (id - 0x1960);
    if (func_0B3738() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_1323B8(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00327C80[slot], fmt, name);
    D_001FC2D8[slot] = D_00327C80[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_001FC2D0[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_001FC2D0[slot] = time;
    }
    if (D_001FC308[slot] != id) {
        D_001FC308[slot] = id;
        D_001FC2F8[slot] = 1;
    }
    D_00327B50[slot].flags |= 3;
    D_001FC300[slot] = 1;
    D_001FC2C0[slot] = D_001FC2B8[slot];
    func_0B3580(slot);
    StartFade(slot);
    if (D_001FC2F8[slot] != 0) {
        D_001FC2F8[slot] = 0;
        func_0B6020(3);
    }
    return 1;
}
