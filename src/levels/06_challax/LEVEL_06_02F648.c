/* RAC5 role
 * Symbol: func_02F648
 * Name: AdvanceActorAlongPath
 * Kind: descriptive
 * Subsystem: Actor movement / Paths
 * Confidence: high
 * Behavior: Moves the actor toward the current target. When the move helper
 *   returns 0, advances the point index and copies the X and Z of the next
 *   path point to the target. Returns 1 when the index passes the last point,
 *   otherwise 0.
 * Evidence: func_02E438 steers the actor or restarts its action. The flags
 *   gain their two low bits and are passed as 32 bits, the only form found
 *   that reproduces the call. The accepted helper declares 64 bits and
 *   compiles to the same bytes with either width. Path points are 16 bytes and
 *   the count is a halfword at +0x14.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x02F648; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x02F648 */
typedef struct Col {
    unsigned char c[4];
} Col;

typedef struct Path {
    char pad_00[4];
    float *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

extern int func_02E438(void *m, void *actor, float *other, Col s, unsigned long flags);

int func_02F648(float *out, void *a, float *b, Path *path, unsigned char *index, Col col, int flags)
{
    float *pt;
    Col c;

    c = col;
    if (((int (*)(void *, void *, float *, Col, int))func_02E438)(out, a, b, c, flags | 3) == 0) {
        *index = *index + 1;
        if (*index >= path->count) {
            return 1;
        }
        pt = (float *)((*index << 4) + (int)path->points);
        out[0] = pt[0];
        out[1] = pt[2];
    }
    return 0;
}
