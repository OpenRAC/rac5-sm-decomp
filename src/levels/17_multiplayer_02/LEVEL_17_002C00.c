/* RAC5 role
 * Symbol: func_002C00
 * Name: UpdatePlayerCamera
 * Kind: descriptive
 * Subsystem: Camera / Callbacks
 * Confidence: medium
 * Behavior: Camera callback of one player: selects the camera record and the
 *   view record of the player, runs the camera update and returns its matrix.
 *   The first three arguments, two angles and a slot number, are not read.
 * Evidence: func_001498 and func_079E10 store the addresses of the records
 *   of the player in two globals, and func_002A20 runs the update steps.
 *   LEVEL_16:0x116A60 calls this function with two angles, a slot and the
 *   player number and copies the returned matrix. The meaning of the second
 *   record is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x002C00; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x002C00 */
extern void func_001498(int player);
extern void func_079E10(int player);
extern void *func_002A20(void);

void *func_002C00(float *horizontal, float *vertical, int slot, int player)
{
    func_001498(player);
    func_079E10(player);
    return func_002A20();
}
