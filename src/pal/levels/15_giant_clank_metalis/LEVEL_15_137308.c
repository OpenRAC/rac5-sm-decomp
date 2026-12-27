/* RAC5 role
 * Symbol: func_137308
 * Name: SetSceneTimer
 * Kind: inferred
 * Subsystem: Giant Clank / Scene update
 * Confidence: low
 * Behavior: Sets the shared Giant Clank value to 50.
 * Evidence: func_0F5FB0 forwards directly to this setter. The change from 60 to 50
 *   suggests a two-second timer, but the units are unconfirmed.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x138A00
 */
extern float D_2F531C;

void func_137308(void)
{
    D_2F531C = 50.0f;
}
