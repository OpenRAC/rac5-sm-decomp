/* RAC5 role
 * Symbol: func_114F18
 * Name: DrawCountdownCaption
 * Kind: descriptive
 * Subsystem: Multiplayer / HUD countdown
 * Confidence: high
 * Behavior: Finds the entry of the four-slot table D_002DF788 that belongs
 *   to the player's object and returns when there is none or when its state is
 *   not 2. It derives a step from 4 down to 1 from the entry's timer, copies
 *   the matching localized string (keys 0x676 to 0x679) into a caption buffer
 *   when the step has changed, and draws the caption at (240, 116) in yellow
 *   before restoring the default colour.
 * Evidence: func_10F9D0 returns a string for a key, func_096BF0 sets the
 *   text colour and func_0989C8 receives the position, the text and a scale of
 *   1. The wording of the four strings was not read.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x114F18; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x114F18 */
typedef unsigned char u8;

typedef struct {
    int obj;
    int state;
    float timer;
    char pad0C[0x14];
} Slot114770;

extern Slot114770 D_002DF788[];
extern char D_002DFAE8[];
extern int D_001B94A0;

extern int func_113490(int a);
extern char *func_10F9D0(int id);
extern char *strcpy(char *dst, const char *src);
extern void func_096DD0(int a, int b);
extern void func_096BF0(unsigned int v);
extern void func_0989C8(short x, short y, const u8 *text,
                          float scale_x, float scale_y);

void func_114F18(int a)
{
    int obj;
    int running;
    int n;
    unsigned int i;
    Slot114770 *s;

    obj = func_113490(a);
    if (obj == 0)
        return;
    s = 0;
    for (i = 0; i < 4; i++) {
        if (D_002DF788[i].obj == obj) {
            s = &D_002DF788[i];
            break;
        }
    }
    if (s == 0)
        return;
    running = 2;
    if ((s->state ^ running) != 0)
        return;
    n = (int)(4.0f - s->timer) + 1;
    if (n != D_001B94A0) {
        if (n == 4) {
            strcpy(D_002DFAE8, func_10F9D0(0x676));
        } else if (n == 3) {
            strcpy(D_002DFAE8, func_10F9D0(0x677));
        } else if (n == 2) {
            strcpy(D_002DFAE8, func_10F9D0(0x678));
        } else if (n == 1) {
            strcpy(D_002DFAE8, func_10F9D0(0x679));
        }
        D_001B94A0 = n;
    }
    func_096DD0(a, 0);
    func_096BF0(0xFF00FFFF);
    func_0989C8(0xF0, 0x74, D_002DFAE8, 1.0f, 1.0f);
    func_096BF0(0xFFFFFFFF);
}
