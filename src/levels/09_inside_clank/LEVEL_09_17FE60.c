/* RAC5 role
 * Symbol: func_17FE60
 * Name: GetCarriedObjectFallTuning
 * Kind: descriptive
 * Subsystem: Moby / Carried object
 * Confidence: high
 * Behavior: Returns the address of the constant record with the fall
 *   settings of a carried object: a drop height, the probe radius and the
 *   gravity per frame.
 * Evidence: No direct call exists; the activate functions of
 *   Lvl09HeartPiece, LevelMP03Cog and MP04CowCrate register the function as
 *   the second callback of the object's class, next to the event handler. The
 *   accepted update LEVEL_09:0x17F418 reads the gravity and the radius from
 *   the same record D_001F24B0, and LEVEL_19:0x15B540 also reads the height.
 *   The two values at 0x08 and 0x0C are not identified.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x17FE60; 73 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x17FE60 */
typedef struct {
    float height;
    float radius;
    float field_08;
    float field_0C;
    float gravity;
} FallTuning;

extern FallTuning D_001F24B0;

FallTuning *func_17FE60(void)
{
    return &D_001F24B0;
}
