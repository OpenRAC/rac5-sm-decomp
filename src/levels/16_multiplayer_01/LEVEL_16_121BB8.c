/* RAC5 role
 * Symbol: func_121BB8
 * Name: GetLockedOptionMask
 * Kind: inferred
 * Subsystem: Multiplayer / Options page
 * Confidence: medium
 * Behavior: Returns the bit mask of the options that may not be changed: 0
 *   while the settings are disabled, 0x20 in mode 2, 0x22 in mode 3 and 0 in
 *   every other mode. The argument is not read; the values are taken from
 *   D_001BC090.
 * Evidence: The options page shifts the result by the number of the selected
 *   entry and refuses the change when the bit is set. The caller passes the
 *   address of the same settings record. The names of the modes are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x121BB8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x121BB8 */
typedef struct { int before; int disabled; int mode; } State;
extern State D_001BC090;
int func_121BB8(State *unused)
{
    int result = 0;
    if (D_001BC090.disabled == 0) {
        if (D_001BC090.mode == 2)
            result = 0x20;
        else if (D_001BC090.mode == 3)
            result = 0x22;
    }
    return result;
}
