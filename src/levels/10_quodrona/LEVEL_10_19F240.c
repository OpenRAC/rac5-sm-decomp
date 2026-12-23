/* RAC5 role
 * Symbol: func_19F240
 * Name: TurnGiantTowardPlayer
 * Kind: descriptive
 * Subsystem: Enemies / Giant
 * Confidence: high
 * Behavior: Turns the giant toward the player for one step and returns how
 *   well it faces the player, as the dot product of the two directions on the
 *   ground plane.
 * Evidence: func_013510 steers an object toward a point with a spring and
 *   returns that dot product. The point is the vector at 0x30 in D_0023E540,
 *   which is taken to be the position of the player. LEVEL_10:0x19ED18, the
 *   movement step of the giant, compares the result to end the turn.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x19F240; one complete USA placement
 */

/* LEVEL_10.REL:0x19F240 */
struct Obj {
    char pad_00[0x58];
    char *p_58;
};

extern char D_0023E540[];
extern char D_0022E3C4[];

float func_013510(struct Obj *a0, char *a1, char *a2, float *a3, char *a4);

float func_19F240(struct Obj *a0)
{
    float tmp[3];
    char *base;
    char *p;
    float *src;

    base = D_0023E540;
    src = (float *)(base + 0x30);
    tmp[0] = *(float *)(base + 0x30);
    tmp[1] = src[1];
    tmp[2] = src[2];
    p = a0->p_58;
    return func_013510(a0, p + 0x110, p + 0x114, tmp, D_0022E3C4);
}
