/* RAC5 role
 * Symbol: func_0B8E40
 * Name: QueueSlotMessage
 * Kind: descriptive
 * Subsystem: HUD / Messages
 * Confidence: medium
 * Behavior: Refuses the request when func_0B8E28 returns 0 or when the shown
 *   flag for this text key is already set. Otherwise it sets the flag, formats
 *   the text for the key with the given name into the buffer of the slot, and
 *   stores the display time. A time of -1 is replaced by one derived from the
 *   combined text lengths. It then marks the slot for display, resets its fade
 *   record, plays sound 3 when a new key was stored and returns 1.
 * Evidence: func_13E838 looks up a string by key and func_0BB828 plays a
 *   global sound by index. The slot tables around D_00215778 are indexed by
 *   the same slot number. The purpose of D_00215778 and D_00215780 is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0B8E40; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0B8E40 */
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

extern char *D_0020D12C;
extern char D_00342480[][0x400];
extern char *D_00215798[];
extern int D_00215790[];
extern int D_002157C8[];
extern unsigned char D_002157B8[];
extern int D_00215778[];
extern int D_00215780[];
extern unsigned char D_002157C0[];
extern Panel D_00342350[];
extern Fade D_00342460[];

extern unsigned int strlen(const char *s);
extern int sprintf(char *buf, const char *fmt, ...);
extern int func_0B8E28(void);
extern char *func_13E838(int key);
extern void func_0B8C70(int slot);
extern int func_0BB828(int index);

static __inline__ void StartFade(int slot)
{
    D_00342460[slot].w = 0;
    D_00342460[slot].x = 0.0f;
    D_00342460[slot].y = 1.0f;
    D_00342460[slot].z = 0.1f;
}
int func_0B8E40(int slot, int id, char *name, unsigned int time)
{
    char *flag;
    char *fmt;
    unsigned int l1;
    unsigned int l2;
    unsigned int t;

    flag = D_0020D12C - (id - 0x1960);
    if (func_0B8E28() == 0) {
        return 0;
    }
    if (*(unsigned char *)flag != 0) {
        return 0;
    }
    *(unsigned char *)flag = 1;
    fmt = func_13E838(id);
    l1 = strlen(fmt);
    l2 = strlen(name);
    sprintf(D_00342480[slot], fmt, name);
    D_00215798[slot] = D_00342480[slot];
    if (time == 0xFFFFFFFF) {
        t = (l1 + l2) / 5 * 30;
        D_00215790[slot] = (int)((float)t * 0.016667f * 30.0f);
    } else {
        D_00215790[slot] = time;
    }
    if (D_002157C8[slot] != id) {
        D_002157C8[slot] = id;
        D_002157B8[slot] = 1;
    }
    D_00342350[slot].flags |= 3;
    D_002157C0[slot] = 1;
    D_00215780[slot] = D_00215778[slot];
    func_0B8C70(slot);
    StartFade(slot);
    if (D_002157B8[slot] != 0) {
        D_002157B8[slot] = 0;
        func_0BB828(3);
    }
    return 1;
}
