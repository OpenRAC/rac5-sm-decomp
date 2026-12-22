/* RAC5 role
 * Symbol: func_0ADF90
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0ADF78 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_128A88 looks up a string by key and func_0B0848 plays a
 *   global sound by index. The slot tables around D_001EB1B8 are indexed by
 *   the same slot number. The purpose of D_001EB1B8 and D_001EB1C0 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0ADF90; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0ADF90 */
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

extern char *D_001E2EAC;
extern char D_00314A00[][0x400];
extern char *D_001EB1D8[];
extern int D_001EB1D0[];
extern int D_001EB208[];
extern unsigned char D_001EB1F8[];
extern int D_001EB1B8[];
extern int D_001EB1C0[];
extern unsigned char D_001EB200[];
extern Panel D_003148D0[];
extern Fade D_003149E0[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0ADF78(void);
extern char *func_128A88(int key);
extern void func_0ADDC0(int slot);
extern int func_0B0848(int index);

static __inline__ void StartFade(int slot)
{
    D_003149E0[slot].w = 0;
    D_003149E0[slot].x = 0.0f;
    D_003149E0[slot].y = 1.0f;
    D_003149E0[slot].z = 0.1f;
}
int func_0ADF90(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_001E2EAC - (id - 0x1960);
    if (func_0ADF78() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_128A88(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00314A00[slot], fmt, name);
    D_001EB1D8[slot] = D_00314A00[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_001EB1D0[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_001EB1D0[slot] = time;
    }
    if (D_001EB208[slot] != id) {
        D_001EB208[slot] = id;
        D_001EB1F8[slot] = 1;
    }
    D_003148D0[slot].flags |= 3;
    D_001EB200[slot] = 1;
    D_001EB1C0[slot] = D_001EB1B8[slot];
    func_0ADDC0(slot);
    StartFade(slot);
    if (D_001EB1F8[slot] != 0) {
        D_001EB1F8[slot] = 0;
        func_0B0848(3);
    }
    return 1;
}
