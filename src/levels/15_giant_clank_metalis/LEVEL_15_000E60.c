/* RAC5 role
 * Symbol: func_000E60
 * Name: GetZoomCameraView
 * Kind: inferred
 * Subsystem: Camera / Callbacks
 * Confidence: medium
 * Behavior: Camera callback of a zoom record. It writes the view angle of
 *   the record to the second argument and the projection scale to the first:
 *   the stored scale, or the one func_060E90 computes from the angle when the
 *   stored scale is 0. It returns the word at the start of the record.
 * Evidence: The aim setup at LEVEL_01:0x068DB8 registers this address with
 *   the camera slot table together with the record at +0xF00 of its object.
 *   func_060E90 takes the tangent of half an angle and applies the aspect
 *   ratio. The meaning of the returned word is not established and the third
 *   argument is not read.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x000E60, LEVEL_21.REL + 0x000E60; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x000E60 */
struct Zoom {
    int mode;
    float scale;
    float angle;
};

extern float func_060E90(float angle);
int func_000E60(float *scale, float *angle, int unused, struct Zoom *zoom)
{
    *angle = zoom->angle;
    if (zoom->scale == 0.0f)
        *scale = func_060E90(zoom->angle);
    else
        *scale = zoom->scale;
    return zoom->mode;
}
