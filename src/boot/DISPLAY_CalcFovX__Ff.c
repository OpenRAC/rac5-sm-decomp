/* RAC5 role
 * Symbol: DISPLAY_CalcFovX__Ff
 * Name: DISPLAY_CalcFovX
 * Kind: recovered
 * Subsystem: Graphics / Projection
 * Confidence: high
 * Behavior: Converts a vertical field of view to a horizontal one in
 *   radians. It takes twice the arc tangent of the display aspect over the
 *   cotangent of half the angle. The aspect is 16:9 when g_AspectRatioID is
 *   not 0 and 4:3 otherwise, scaled by g_AspectRatioMult.
 * Evidence: The boot symbol table names this address, and CAMERA_SetFov
 *   passes the result to CAMERA_SetFovX. The body calls tanf and atan2f and
 *   only reads the two aspect globals.
 * Scope: SCUS_976.15, BOOT 0x01E89518, one placement
 */

/* USA boot 0x01E89518, 140 bytes. */
extern int g_AspectRatioID;
extern float g_AspectRatioMult;
extern float tanf(float x);
extern float atan2f(float y, float x);

float DISPLAY_CalcFovX__Ff(float fov_y)
{
    float x = 1.0f / tanf(fov_y * 0.5f);
    float y;

    if (g_AspectRatioID != 0)
        y = g_AspectRatioMult * 16.0f / 9.0f;
    else
        y = g_AspectRatioMult * 4.0f / 3.0f;
    return atan2f(y, x) * 2.0f;
}
