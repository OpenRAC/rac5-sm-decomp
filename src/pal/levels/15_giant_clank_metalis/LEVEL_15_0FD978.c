/* RAC5 role
 * Symbol: func_0FD978
 * Name: SetHomingVectors
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: medium
 * Behavior: Adds the supplied rate times 25 to the stored speed and replaces both
 *   three-component vectors.
 * Evidence: UpdateHomingObjectState and UpdateTurrets use this setter. Only speed
 *   accumulates. The vector coordinate space is uncertain.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0FEBA8
 */
typedef struct {
    float f[2];
    int flag;
} Vec12;

typedef struct {
    float f[2];
    float speed;
    Vec12 a;
    Vec12 b;
} Target;

void func_0FD978(Target *dst, Vec12 *a, Vec12 *b, float scale)
{
    dst->speed += scale * 25.0f;
    dst->a = *a;
    dst->b = *b;
}
