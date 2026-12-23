/* RAC5 role
 * Symbol: CAMERA_SetFov__Ff
 * Name: CAMERA_SetFov
 * Kind: recovered
 * Subsystem: Camera / Field of view
 * Confidence: high
 * Behavior: Sets the field of view of the camera. The vertical angle is
 *   stored in the camera record at 0xF8, converted to the horizontal angle for
 *   the current screen shape, and the horizontal angle is set.
 * Evidence: The name is the symbol of the same function in the main
 *   executable. func_05E3B0 converts the angle with the aspect ratio, and
 *   func_001010 stores the horizontal angle with the sine, cosine and tangent
 *   of its half.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x000FC8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x000FC8 */
typedef struct {
    char pad_00[0xF8];
    float f_F8;
} Node;

extern Node *D_0FD3B4;
extern float func_05E3B0(float);
extern void func_001010(float);

void CAMERA_SetFov__Ff(float a0)
{
    float r;

    D_0FD3B4->f_F8 = a0;
    r = func_05E3B0(a0);
    func_001010(r);
}
