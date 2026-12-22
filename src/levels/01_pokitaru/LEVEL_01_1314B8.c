/* RAC5 role
 * Symbol: func_1314B8
 * Name: PlayAreaAttackHitSound
 * Kind: inferred
 * Subsystem: Audio / Positional sounds
 * Confidence: medium
 * Behavior: Starts the sound D_00206F30 at an object with the volume, pitch
 *   and distance values stored in the sound itself. Does nothing when the
 *   sound is not loaded.
 * Evidence: func_0809D0 starts a positional sound for an object and receives
 *   four floats from the sound record. The function that reports the hits of a
 *   swept attack calls this one for the owner of the attack. The sound itself
 *   is not identified.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1314B8; 46 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1314B8 */
typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Rec;

extern Rec *D_00206F30;

void func_0809D0(void *a, Rec *b, int c, int d, int e, int f, int g, int h,
                 float i, float j, float k, float l);

void func_1314B8(void *a0)
{
    Rec *p = D_00206F30;

    if (p == 0) {
        return;
    }
    func_0809D0(a0, p, 0, 0, 0, 0, 0, 1,
                p->f14, p->f18, p->f1C, p->f20);
}
