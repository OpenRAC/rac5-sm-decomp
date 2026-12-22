/* RAC5 role
 * Symbol: func_113F00
 * Name: DrawCountdownCaption
 * Kind: descriptive
 * Subsystem: Multiplayer / HUD countdown
 * Confidence: high
 * Behavior: Finds the entry of the four-slot table D_002D0908 that belongs
 *   to the player's object and returns when there is none or when its state is
 *   not 2. It derives a step from 4 down to 1 from the entry's timer, copies
 *   the matching localized string (keys 0x676 to 0x679) into a caption buffer
 *   when the step has changed, and draws the caption at (240, 116) in yellow
 *   before restoring the default colour.
 * Evidence: func_10E8A8 returns a string for a key, func_096858 sets the
 *   text colour and func_098630 receives the position, the text and a scale of
 *   1. The wording of the four strings was not read.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x113F00; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x113F00 */
typedef unsigned char u8;

typedef struct {
    int obj;
    int state;
    float timer;
    char pad0C[0x14];
} Slot114770;

extern Slot114770 D_002D0908[];
extern char D_002D0C68[];
extern int D_001AB920;

extern int func_112478(int a);
extern char *func_10E8A8(int id);
extern char *strcpy(char *dst, const char *src);
extern void func_096A38(int a, int b);
extern void func_096858(unsigned int v);
extern void func_098630(short x, short y, const u8 *text,
                          float scale_x, float scale_y);

void func_113F00(int a)
{
    int obj;
    int running;
    int n;
    unsigned int i;
    Slot114770 *s;

    obj = func_112478(a);
    if (obj == 0)
        return;
    s = 0;
    for (i = 0; i < 4; i++) {
        if (D_002D0908[i].obj == obj) {
            s = &D_002D0908[i];
            break;
        }
    }
    if (s == 0)
        return;
    running = 2;
    if ((s->state ^ running) != 0)
        return;
    n = (int)(4.0f - s->timer) + 1;
    if (n != D_001AB920) {
        if (n == 4) {
            strcpy(D_002D0C68, func_10E8A8(0x676));
        } else if (n == 3) {
            strcpy(D_002D0C68, func_10E8A8(0x677));
        } else if (n == 2) {
            strcpy(D_002D0C68, func_10E8A8(0x678));
        } else if (n == 1) {
            strcpy(D_002D0C68, func_10E8A8(0x679));
        }
        D_001AB920 = n;
    }
    func_096A38(a, 0);
    func_096858(0xFF00FFFF);
    func_098630(0xF0, 0x74, D_002D0C68, 1.0f, 1.0f);
    func_096858(0xFFFFFFFF);
}
