/* RAC5 role
 * Symbol: func_044BD8
 * Name: UpdateMoveFromStick
 * Kind: descriptive
 * Subsystem: Player / Input
 * Confidence: high
 * Behavior: Turns two stick bytes and the button word into the movement of
 *   an actor. Unless the state is 0x48, held direction buttons replace the
 *   stick axes, flag bit 52 is set while a button of the mask 0xC00 is held or
 *   the input mode is 2, and otherwise a stick axis above 0.01 clears it. The
 *   bit is also cleared when func_033E78 returns 0 or the state is 1.
 *   func_044940 then writes the movement vector and its value is returned. The
 *   last argument is not read.
 * Evidence: func_033ED8 converts a stick byte to an axis value, func_0810D0
 *   and func_081108 test the left and right buttons, and func_044940 projects
 *   the axes on the ground plane and returns the length. The caller stores the
 *   result as the strength of the movement. The byte at 0x392 is cleared when
 *   flag bit 52 becomes set; its use is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x044BD8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x044BD8 */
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

extern Input *D_001E2EAC;
extern float fabsf(float);

extern float func_033ED8(long);
extern int func_0810D0(int);
extern int func_081108(int);
extern long long func_033E78(Obj *);
extern float func_044940(Obj *, float *, float, float);

float func_044BD8(Obj *obj, float *move, long a2, long a3, int in, int unused)
{
    float x, y;
    unsigned long long was;
    int m;
    unsigned long long now;

    x = func_033ED8(a2);
    y = func_033ED8(a3);
    was = (obj->flags >> 52) & 1;
    if (obj->state != 0x48) {
        if (func_0810D0(in))
            x = 1.0f;
        else if (func_081108(in))
            x = -1.0f;
        if (in & 0x10)
            y = 1.0f;
        else if (in & 0x40)
            y = -1.0f;
        m = D_001E2EAC->mode == 2;
        if ((in & 0xC00) != 0 || m) {
            obj->flags |= 1ULL << 52;
        } else if (fabsf(x) > 0.01f || fabsf(y) > 0.01f) {
            obj->flags &= ~(1ULL << 52);
        }
    }
    if (func_033E78(obj) == 0 || obj->state == 1)
        obj->flags &= ~(1ULL << 52);
    if (was == 0) {
        now = (obj->flags >> 52) & 1;
        if (now)
            obj->b392 = 0;
    }
    return func_044940(obj, move, x, y);
}
