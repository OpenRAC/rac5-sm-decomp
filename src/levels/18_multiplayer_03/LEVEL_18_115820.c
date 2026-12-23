/* RAC5 role
 * Symbol: func_115820
 * Name: UpdateFixedViewCamera
 * Kind: descriptive
 * Subsystem: Camera / System update
 * Confidence: medium
 * Behavior: Update callback of a multiplayer camera. It sets the vertical
 *   field of view of the record to about 31.5 degrees, runs the player's
 *   normal camera update and copies the resulting matrix into the record. It
 *   then lets the common record update write the two view angles and returns
 *   its matrix.
 * Evidence: The function is installed with the camera system routine that
 *   stores an update callback and a record for a slot. func_002C70 selects a
 *   player and runs its camera update, and func_000FE0 copies the vertical
 *   angle and derives the horizontal one from the aspect ratio. What the
 *   unused words at 0x4C hold is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x115820; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x115820 */
typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Matrix *matrix;
    float horizontal_fov;
    float vertical_fov;
    Matrix copy;
    char pad4C[8];
    int player;
} CameraRecord;

extern Matrix *func_002C70(float *horizontal, float *vertical, int slot, int player);
extern Matrix *func_000FE0(float *horizontal, float *vertical, int slot, CameraRecord *record);

Matrix *func_115820(float *horizontal, float *vertical, int slot, CameraRecord *record)
{
    record->vertical_fov = 0.5497787594795227f;
    record->copy = *func_002C70(horizontal, vertical, slot, record->player);
    return func_000FE0(horizontal, vertical, slot, record);
}
