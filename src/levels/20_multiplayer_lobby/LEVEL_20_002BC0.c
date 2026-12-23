/* RAC5 role
 * Symbol: func_002BC0
 * Name: UpdatePlayerCamera
 * Kind: descriptive
 * Subsystem: Camera / Callbacks
 * Confidence: medium
 * Behavior: Camera callback of one player: selects the camera record and the
 *   view record of the player, runs the camera update and returns its matrix.
 *   The first three arguments, two angles and a slot number, are not read.
 * Evidence: func_001458 and func_067008 store the addresses of the records
 *   of the player in two globals, and func_0029E0 runs the update steps.
 *   LEVEL_16:0x116A60 calls this function with two angles, a slot and the
 *   player number and copies the returned matrix. The meaning of the second
 *   record is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x002BC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x002BC0 */
extern void func_001458(int player);
extern void func_067008(int player);
extern void *func_0029E0(void);

void *func_002BC0(float *horizontal, float *vertical, int slot, int player)
{
    func_001458(player);
    func_067008(player);
    return func_0029E0();
}
