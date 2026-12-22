/* RAC5 role
 * Symbol: func_043F88
 * Name: UpdateMoveFromStick
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Turns two stick bytes and the button word into the movement of
 *   an actor. Unless the state is 0x48, held direction buttons replace the
 *   stick axes, flag bit 52 is set while a button of the mask 0xC00 is held or
 *   the input mode is 2, and otherwise a stick axis above 0.01 clears it. The
 *   bit is also cleared when func_0335A0 returns 0 or the state is 1.
 *   func_043CF0 then writes the movement vector and its value is returned. The
 *   last argument is not read.
 * Evidence: func_033600 converts a stick byte to an axis value, func_079830
 *   and func_079868 test the left and right buttons, and func_043CF0 projects
 *   the axes on the ground plane and returns the length. The caller stores the
 *   result as the strength of the movement. The byte at 0x392 is cleared when
 *   flag bit 52 becomes set; its use is not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x043F88; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x043F88 */
typedef struct {
    char pad0[0x24];
    int mode;
} Input;

typedef struct {
    char pad0[0x100];
    short state;
    char pad102[0x392 - 0x102];
    char b392;
    char pad393[0x960 - 0x393];
    unsigned long long flags;
} Obj;

extern Input *D_001A1AB4;
extern float fabsf(float);

extern float func_033600(long);
extern int func_079830(int);
extern int func_079868(int);
extern long long func_0335A0(Obj *);
extern float func_043CF0(Obj *, float *, float, float);

float func_043F88(Obj *obj, float *move, long a2, long a3, int in, int unused)
{
    float x, y;
    unsigned long long was;
    int m;
    unsigned long long now;

    x = func_033600(a2);
    y = func_033600(a3);
    was = (obj->flags >> 52) & 1;
    if (obj->state != 0x48) {
        if (func_079830(in))
            x = 1.0f;
        else if (func_079868(in))
            x = -1.0f;
        if (in & 0x10)
            y = 1.0f;
        else if (in & 0x40)
            y = -1.0f;
        m = D_001A1AB4->mode == 2;
        if ((in & 0xC00) != 0 || m) {
            obj->flags |= 1ULL << 52;
        } else if (fabsf(x) > 0.01f || fabsf(y) > 0.01f) {
            obj->flags &= ~(1ULL << 52);
        }
    }
    if (func_0335A0(obj) == 0 || obj->state == 1)
        obj->flags &= ~(1ULL << 52);
    if (was == 0) {
        now = (obj->flags >> 52) & 1;
        if (now)
            obj->b392 = 0;
    }
    return func_043CF0(obj, move, x, y);
}
