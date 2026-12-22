/* RAC5 role
 * Symbol: func_1B6478
 * Name: UpdateFallingObject
 * Kind: descriptive
 * Subsystem: Effects / Impact
 * Confidence: high
 * Behavior: Lowers the remaining fall time of an object by 1/45. While time
 *   remains, copies the linked position with func_136C80 and sets the height
 *   to D_0026F55C plus 60 times the remaining time. When the time is over,
 *   lands the object with func_1B6BB0 and, when the player is within a squared
 *   ground distance of 2.5, hits the player with an amount from D_00270340.
 * Evidence: The class table names this function LunaRock::update.
 *   func_1B6BB0 sets the final height and starts the impact effects.
 *   func_040D98 passes an element, a hit class, a position, a source and an
 *   amount to the player record D_002843D0. The table is indexed with the
 *   value of func_0288B8, which is taken to be the difficulty.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B6478; one complete USA placement
 */

/* LEVEL_08.REL:0x1B6478 */
typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x1C];
    int w58;
    char pad5C[0x14];
    float f70;
} Obj;

extern float D_002843D0[];
extern float D_00270340[];
extern float D_0026F55C;

extern void func_1B6BB0(Obj *o);
extern int func_0288B8(void);
extern void func_040D98(int a, int b, float *pos, int c, Obj *o, float f);
extern void func_136C80(Obj *a, Obj *b, int c);

void func_1B6478(Obj *o)
{
    float t;
    float dx;
    float dz;
    float *p;

    t = o->f70 - 0.02222222276031971f;
    o->f70 = t;
    if (t <= 0.0f) {
        func_1B6BB0(o);
        p = o->pos;
        dx = p[0] - D_002843D0[12];
        dz = p[2] - D_002843D0[14];
        if (dx * dx + dz * dz <= 2.5f) {
            func_040D98(0, 3, p, 0, o, D_00270340[func_0288B8()]);
        }
    } else {
        func_136C80(o, o, o->w58);
        o->pos[1] = D_0026F55C + o->f70 * 60.0f;
    }
}
