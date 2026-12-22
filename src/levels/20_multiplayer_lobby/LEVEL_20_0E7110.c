/* RAC5 role
 * Symbol: func_0E7110
 * Name: DrawCountdownCaption
 * Kind: descriptive
 * Subsystem: Multiplayer / HUD countdown
 * Confidence: high
 * Behavior: Finds the entry of the four-slot table D_00202B68 that belongs
 *   to the player's object and returns when there is none or when its state is
 *   not 2. It derives a step from 4 down to 1 from the entry's timer, copies
 *   the matching localized string (keys 0x676 to 0x679) into a caption buffer
 *   when the step has changed, and draws the caption at (240, 116) in yellow
 *   before restoring the default colour.
 * Evidence: func_0E2118 returns a string for a key, func_081A58 sets the
 *   text colour and func_083830 receives the position, the text and a scale of
 *   1. The wording of the four strings was not read.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E7110; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E7110 */
typedef unsigned char u8;

typedef struct {
    int obj;
    int state;
    float timer;
    char pad0C[0x14];
} Slot114770;

extern Slot114770 D_00202B68[];
extern char D_00202EC0[];
extern int D_0011A9D0;

extern int func_0E5858(int a);
extern char *func_0E2118(int id);
extern char *strcpy(char *dst, const char *src);
extern void func_081C38(int a, int b);
extern void func_081A58(unsigned int v);
extern void func_083830(short x, short y, const u8 *text,
                          float scale_x, float scale_y);

void func_0E7110(int a)
{
    int obj;
    int running;
    int n;
    unsigned int i;
    Slot114770 *s;

    obj = func_0E5858(a);
    if (obj == 0)
        return;
    s = 0;
    for (i = 0; i < 4; i++) {
        if (D_00202B68[i].obj == obj) {
            s = &D_00202B68[i];
            break;
        }
    }
    if (s == 0)
        return;
    running = 2;
    if ((s->state ^ running) != 0)
        return;
    n = (int)(4.0f - s->timer) + 1;
    if (n != D_0011A9D0) {
        if (n == 4) {
            strcpy(D_00202EC0, func_0E2118(0x676));
        } else if (n == 3) {
            strcpy(D_00202EC0, func_0E2118(0x677));
        } else if (n == 2) {
            strcpy(D_00202EC0, func_0E2118(0x678));
        } else if (n == 1) {
            strcpy(D_00202EC0, func_0E2118(0x679));
        }
        D_0011A9D0 = n;
    }
    func_081C38(a, 0);
    func_081A58(0xFF00FFFF);
    func_083830(0xF0, 0x74, D_00202EC0, 1.0f, 1.0f);
    func_081A58(0xFFFFFFFF);
}
