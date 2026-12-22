/* RAC5 role
 * Symbol: func_0B1D10
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0B1CF8 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_12DD30 looks up a string by key and func_0B45C8 plays a
 *   global sound by index. The slot tables around D_001EB638 are indexed by
 *   the same slot number. The purpose of D_001EB638 and D_001EB640 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0B1D10; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0B1D10 */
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

extern char *D_001E332C;
extern char D_00313B40[][0x400];
extern char *D_001EB658[];
extern int D_001EB650[];
extern int D_001EB688[];
extern unsigned char D_001EB678[];
extern int D_001EB638[];
extern int D_001EB640[];
extern unsigned char D_001EB680[];
extern Panel D_00313A10[];
extern Fade D_00313B20[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B1CF8(void);
extern char *func_12DD30(int key);
extern void func_0B1B40(int slot);
extern int func_0B45C8(int index);

static __inline__ void StartFade(int slot)
{
    D_00313B20[slot].w = 0;
    D_00313B20[slot].x = 0.0f;
    D_00313B20[slot].y = 1.0f;
    D_00313B20[slot].z = 0.1f;
}
int func_0B1D10(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_001E332C - (id - 0x1960);
    if (func_0B1CF8() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_12DD30(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00313B40[slot], fmt, name);
    D_001EB658[slot] = D_00313B40[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_001EB650[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_001EB650[slot] = time;
    }
    if (D_001EB688[slot] != id) {
        D_001EB688[slot] = id;
        D_001EB678[slot] = 1;
    }
    D_00313A10[slot].flags |= 3;
    D_001EB680[slot] = 1;
    D_001EB640[slot] = D_001EB638[slot];
    func_0B1B40(slot);
    StartFade(slot);
    if (D_001EB678[slot] != 0) {
        D_001EB678[slot] = 0;
        func_0B45C8(3);
    }
    return 1;
}
