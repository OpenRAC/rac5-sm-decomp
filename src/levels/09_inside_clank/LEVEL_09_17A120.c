/* RAC5 role
 * Symbol: func_17A120
 * Name: LeaveLaserTracerScope
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: medium
 * Behavior: Ends the use of the scope. It clears a flag of the weapon and
 *   one value of the player, lets the zoom shrink by 1/6 per frame and starts
 *   animation 0. The second argument is not read.
 * Evidence: func_0797A8 blends an animation in. LEVEL_01:0x182F90, the
 *   update of the scope, calls it and passes the settings entry of the upgrade
 *   level. The meaning of the cleared flag and of the player value is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17A120; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x17A120 */
typedef struct {
    char pad00[0xFEC];
    int fFEC;
} Sub2;

typedef struct {
    void *f00;
    char pad04[0x260];
    float f264;
} Sub;

typedef struct {
    char pad00[0x58];
    Sub *f58;
    char pad5C[8];
    int f64;
} Rec;

void func_0797A8(void *a, int b, int c, int d, float e, float f);

void func_17A120(Rec *a0, void *tuning)
{
    Sub *p;
    Sub2 *q;

    p = a0->f58;
    q = p->f00;
    a0->f64 &= 0xFFFBFFFF;
    q->fFEC = 0;
    p->f264 = -1.0f / 6.0f;
    func_0797A8(a0, 0, 0, 1, 0.1f, 0.0f);
}
