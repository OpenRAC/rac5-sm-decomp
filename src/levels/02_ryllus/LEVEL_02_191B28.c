/* RAC5 role
 * Symbol: func_191B28
 * Name: PlayAreaAttackHitSound
 * Kind: inferred
 * Subsystem: Audio / Positional sounds
 * Confidence: medium
 * Behavior: Starts the sound D_0021CBC0 at an object with the volume, pitch
 *   and distance values stored in the sound itself. Does nothing when the
 *   sound is not loaded.
 * Evidence: func_0872A0 starts a positional sound for an object and receives
 *   four floats from the sound record. The function that reports the hits of a
 *   swept attack calls this one for the owner of the attack. The sound itself
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x191B28; 46 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x191B28 */
typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

extern Rec *D_0021CBC0;

void func_0872A0(void *a, Rec *b, int c, int d, int e, int f, int g, int h,
                 float i, float j, float k, float l);

void func_191B28(void *a0)
{
    Rec *p = D_0021CBC0;

    if (p == 0) {
        return;
    }
    func_0872A0(a0, p, 0, 0, 0, 0, 0, 1,
                p->f14, p->f18, p->f1C, p->f20);
}
