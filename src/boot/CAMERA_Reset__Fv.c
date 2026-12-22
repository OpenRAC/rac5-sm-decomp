/* RAC5 role
 * Symbol: CAMERA_Reset__Fv
 * Name: CAMERA_Reset
 * Kind: recovered
 * Subsystem: Camera
 * Confidence: high
 * Behavior: Resets the vertical aspect multiplier, clears both camera records
 *   and gives the first a 512 by 416 viewport. Then selects each camera in
 *   turn and installs its default depth range, an identity matrix and the
 *   default field of view. Ends on camera 0 and sets the flag byte field_116
 *   of the first camera_initialized records.
 * Evidence: The boot symbol table names this address.
 *   CAMERA_SetCurrentCamera__FUi and CAMERA_SetFov__Ff are called once per
 *   record. The meaning of field_F0 and of the flag bytes is not established.
 * Scope: SCUS_976.15, BOOT 0x01E68658, one placement
 */

/* USA boot 0x01E68658, 452 bytes. camera_state is the word that
 * CAMERA_PreUpdate__Fv reads: one member of a record, reloaded after each
 * member store. The record array has no name in the boot symbol table.
 */
typedef struct MATRIX4 { float m[16]; } MATRIX4;

typedef struct {
    MATRIX4 matrix;
    unsigned char unknown_40[0x80 - 0x40];
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    unsigned char unknown_90[0xF0 - 0x90];
    int field_F0;
    unsigned char unknown_F4[0x10C - 0xF4];
    float field_10C;
    float field_110;
    unsigned char field_114;
    unsigned char field_115;
    unsigned char field_116;
    unsigned char field_117;
} tCAMERA;

typedef struct {
    tCAMERA *current;
} tCAMERA_STATE;

extern tCAMERA_STATE camera_state;
extern int camera_initialized;
extern tCAMERA D_01F61BC0[2];
extern MATRIX4 g_identityMatrix;
extern float g_YAspectMultiplier;

extern void *memset(void *dest, int value, unsigned int n);
extern void CAMERA_SetCurrentCamera__FUi(unsigned int id);
extern void CAMERA_SetFov__Ff(float fov);

void CAMERA_Reset__Fv(void) {
    unsigned int i;
    unsigned int n;

    g_YAspectMultiplier = 1.0f;
    memset(D_01F61BC0, 0, sizeof(D_01F61BC0));
    D_01F61BC0[0].field_80 = 0.0f;
    D_01F61BC0[0].field_84 = 0.0f;
    D_01F61BC0[0].field_88 = 512.0f;
    D_01F61BC0[0].field_8C = 416.0f;
    for (i = 0; i < 2; i++) {
        CAMERA_SetCurrentCamera__FUi(i);
        camera_state.current->field_110 = 10000.0f;
        camera_state.current->field_10C = 1.0f;
        camera_state.current->field_F0 = 0;
        camera_state.current->matrix = g_identityMatrix;
        camera_state.current->field_116 = 0;
        CAMERA_SetFov__Ff(0.54977876f);
    }
    CAMERA_SetCurrentCamera__FUi(0);
    for (n = 0; n < (unsigned int)camera_initialized; n++)
        D_01F61BC0[n].field_116 = 1;
}
