/* RAC5 role
 * Symbol: func_0BA060
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0BA048 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_138768 looks up a string by key and func_0BC930 plays a
 *   global sound by index. The slot tables around D_00211278 are indexed by
 *   the same slot number. The purpose of D_00211278 and D_00211280 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0BA060; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0BA060 */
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

extern char *D_00208C2C;
extern char D_0033F180[][0x400];
extern char *D_00211298[];
extern int D_00211290[];
extern int D_002112C8[];
extern unsigned char D_002112B8[];
extern int D_00211278[];
extern int D_00211280[];
extern unsigned char D_002112C0[];
extern Panel D_0033F050[];
extern Fade D_0033F160[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0BA048(void);
extern char *func_138768(int key);
extern void func_0B9E90(int slot);
extern int func_0BC930(int index);

static __inline__ void StartFade(int slot)
{
    D_0033F160[slot].w = 0;
    D_0033F160[slot].x = 0.0f;
    D_0033F160[slot].y = 1.0f;
    D_0033F160[slot].z = 0.1f;
}
int func_0BA060(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_00208C2C - (id - 0x1960);
    if (func_0BA048() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_138768(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_0033F180[slot], fmt, name);
    D_00211298[slot] = D_0033F180[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_00211290[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_00211290[slot] = time;
    }
    if (D_002112C8[slot] != id) {
        D_002112C8[slot] = id;
        D_002112B8[slot] = 1;
    }
    D_0033F050[slot].flags |= 3;
    D_002112C0[slot] = 1;
    D_00211280[slot] = D_00211278[slot];
    func_0B9E90(slot);
    StartFade(slot);
    if (D_002112B8[slot] != 0) {
        D_002112B8[slot] = 0;
        func_0BC930(3);
    }
    return 1;
}
