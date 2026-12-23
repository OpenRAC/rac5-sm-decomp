/* RAC5 role
 * Symbol: func_000E58
 * Name: GetCameraMatrix
 * Kind: descriptive
 * Subsystem: Camera / Callbacks
 * Confidence: high
 * Behavior: Camera callback for a fixed view. It returns the matrix that was
 *   registered with it and leaves the scale, the view angle and the camera
 *   number alone.
 * Evidence: No direct call exists: LEVEL_01:0x03F198 and LEVEL_01:0x142F50
 *   register this address for camera 0 together with a matrix, through
 *   CAMERA_SetSystemUpdate and LEVEL_01:0x0010F0. The mangled name of
 *   CAMERA_SetSystemUpdate gives the callback two float pointers, a camera
 *   number, a data pointer and a matrix pointer as its result, and the
 *   neighbour LEVEL_01:0x001378 writes a scale and a view angle through the
 *   first two.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x000E58, LEVEL_21.REL + 0x000E58; 16
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x000E58 */
typedef struct Matrix Matrix;

Matrix *func_000E58(float *scale, float *angle, int system, void *matrix)
{
    return matrix;
}
