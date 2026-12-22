/* RAC5 role
 * Symbol: func_0B3538
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0B3520 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_130780 looks up a string by key and func_0B5E08 plays a
 *   global sound by index. The slot tables around D_00214938 are indexed by
 *   the same slot number. The purpose of D_00214938 and D_00214940 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0B3538; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0B3538 */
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

extern char *D_0020C62C;
extern char D_00342B00[][0x400];
extern char *D_00214958[];
extern int D_00214950[];
extern int D_00214988[];
extern unsigned char D_00214978[];
extern int D_00214938[];
extern int D_00214940[];
extern unsigned char D_00214980[];
extern Panel D_003429D0[];
extern Fade D_00342AE0[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B3520(void);
extern char *func_130780(int key);
extern void func_0B3368(int slot);
extern int func_0B5E08(int index);

static __inline__ void StartFade(int slot)
{
    D_00342AE0[slot].w = 0;
    D_00342AE0[slot].x = 0.0f;
    D_00342AE0[slot].y = 1.0f;
    D_00342AE0[slot].z = 0.1f;
}
int func_0B3538(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_0020C62C - (id - 0x1960);
    if (func_0B3520() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_130780(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00342B00[slot], fmt, name);
    D_00214958[slot] = D_00342B00[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_00214950[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_00214950[slot] = time;
    }
    if (D_00214988[slot] != id) {
        D_00214988[slot] = id;
        D_00214978[slot] = 1;
    }
    D_003429D0[slot].flags |= 3;
    D_00214980[slot] = 1;
    D_00214940[slot] = D_00214938[slot];
    func_0B3368(slot);
    StartFade(slot);
    if (D_00214978[slot] != 0) {
        D_00214978[slot] = 0;
        func_0B5E08(3);
    }
    return 1;
}
