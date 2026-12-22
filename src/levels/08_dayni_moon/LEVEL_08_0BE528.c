/* RAC5 role
 * Symbol: func_0BE528
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0BE510 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_1438F0 looks up a string by key and func_0C0F10 plays a
 *   global sound by index. The slot tables around D_00245178 are indexed by
 *   the same slot number. The purpose of D_00245178 and D_00245180 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0BE528; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0BE528 */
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

extern char *D_0023CB2C;
extern char D_00376F00[][0x400];
extern char *D_00245198[];
extern int D_00245190[];
extern int D_002451C8[];
extern unsigned char D_002451B8[];
extern int D_00245178[];
extern int D_00245180[];
extern unsigned char D_002451C0[];
extern Panel D_00376DD0[];
extern Fade D_00376EE0[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0BE510(void);
extern char *func_1438F0(int key);
extern void func_0BE358(int slot);
extern int func_0C0F10(int index);

static __inline__ void StartFade(int slot)
{
    D_00376EE0[slot].w = 0;
    D_00376EE0[slot].x = 0.0f;
    D_00376EE0[slot].y = 1.0f;
    D_00376EE0[slot].z = 0.1f;
}
int func_0BE528(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_0023CB2C - (id - 0x1960);
    if (func_0BE510() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_1438F0(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00376F00[slot], fmt, name);
    D_00245198[slot] = D_00376F00[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_00245190[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_00245190[slot] = time;
    }
    if (D_002451C8[slot] != id) {
        D_002451C8[slot] = id;
        D_002451B8[slot] = 1;
    }
    D_00376DD0[slot].flags |= 3;
    D_002451C0[slot] = 1;
    D_00245180[slot] = D_00245178[slot];
    func_0BE358(slot);
    StartFade(slot);
    if (D_002451B8[slot] != 0) {
        D_002451B8[slot] = 0;
        func_0C0F10(3);
    }
    return 1;
}
