/* RAC5 role
 * Symbol: func_002C70
 * Name: UpdatePlayerCamera
 * Kind: descriptive
 * Subsystem: Camera / Callbacks
 * Confidence: medium
 * Behavior: Camera callback of one player: selects the camera record and the
 *   view record of the player, runs the camera update and returns its matrix.
 *   The first three arguments, two angles and a slot number, are not read.
 * Evidence: func_001508 and func_078D18 store the addresses of the records
 *   of the player in two globals, and func_002A90 runs the update steps.
 *   LEVEL_16:0x116A60 calls this function with two angles, a slot and the
 *   player number and copies the returned matrix. The meaning of the second
 *   record is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x002C70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x002C70 */
extern void func_001508(int player);
extern void func_078D18(int player);
extern void *func_002A90(void);

void *func_002C70(float *horizontal, float *vertical, int slot, int player)
{
    func_001508(player);
    func_078D18(player);
    return func_002A90();
}
