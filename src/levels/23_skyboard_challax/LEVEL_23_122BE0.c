/* RAC5 role
 * Symbol: func_122BE0
 * Name: PlayAreaAttackHitSound
 * Kind: inferred
 * Subsystem: Audio / Positional sounds
 * Confidence: medium
 * Behavior: Starts the sound D_001DA32C at an object with the volume, pitch
 *   and distance values stored in the sound itself. Does nothing when the
 *   sound is not loaded.
 * Evidence: func_077DD0 starts a positional sound for an object and receives
 *   four floats from the sound record. The function that reports the hits of a
 *   swept attack calls this one for the owner of the attack. The sound itself
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x122BE0; 46 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x122BE0 */
typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

extern Rec *D_001DA32C;

void func_077DD0(void *a, Rec *b, int c, int d, int e, int f, int g, int h,
                 float i, float j, float k, float l);

void func_122BE0(void *a0)
{
    Rec *p = D_001DA32C;

    if (p == 0) {
        return;
    }
    func_077DD0(a0, p, 0, 0, 0, 0, 0, 1,
                p->f14, p->f18, p->f1C, p->f20);
}
