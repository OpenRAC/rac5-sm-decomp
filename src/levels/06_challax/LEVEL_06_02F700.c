/* RAC5 role
 * Symbol: func_02F700
 * Name: FollowWaypointList
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Moves an actor toward the current waypoint with func_02E2E0 and
 *   flag bits 0 and 1 added. When the move returns 0, advances the waypoint
 *   index and copies the x and z of the next point to the path record. Returns
 *   1 when the index has passed the last point, otherwise 0.
 * Evidence: The waypoints are four-float records with their count at 0x14 of
 *   the list, and the index is a byte of the caller. The step length limit is
 *   0.2.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x02F700; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x02F700 */
typedef struct Ent031C28 {
    float x;
    float y;
    float z;
    float w;
} Ent031C28;

typedef struct Tbl031C28 {
    unsigned char pad_00[4];
    Ent031C28 *recs_04;
    unsigned char pad_08[0xC];
    unsigned short count_14;
} Tbl031C28;

extern int func_02E2E0(float amount, char *out, char *actor, float *other, int flags);

int func_02F700(float *out, char *actor, float *other, Tbl031C28 *tbl, unsigned char *cnt, int flags)
{
    Ent031C28 *e;

    if (func_02E2E0(0.2f, (char *)out, actor, other, flags | 3) == 0) {
        (*cnt)++;
        if (*cnt >= tbl->count_14)
            return 1;
        e = (Ent031C28 *)(*cnt * sizeof(Ent031C28) + (unsigned int)tbl->recs_04);
        out[0] = e->x;
        out[1] = e->z;
    }
    return 0;
}
