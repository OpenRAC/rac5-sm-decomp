/* RAC5 role
 * Symbol: CAMERA_Update__Fv
 * Name: CAMERA_Update
 * Kind: recovered
 * Subsystem: Camera
 * Confidence: high
 * Behavior: For each initialized camera, selects it, runs its two camera
 *   systems, copies the active system's matrix into the camera, sets two flag
 *   bytes and applies the field of view returned by that system. A system
 *   without an update function supplies a null matrix pointer.
 * Evidence: The boot symbol table names this address.
 *   CAMERA_SetCurrentCamera__FUi starts each pass and CAMERA_SetFovX__Ff and
 *   CAMERA_StoreThisFrameLastUpdatedFov__Fv end it. The purpose of the two
 *   flag bytes is not established.
 * Scope: SCUS_976.15, BOOT 0x01E688B8, one placement
 */

/* USA boot 0x01E688B8, 444 bytes. camera_state is the word that
 * CAMERA_PreUpdate__Fv reads, declared as the member of a record. Record and
 * field names are descriptive; only the fields this body touches are declared.
 */
typedef struct MATRIX4 { float m[16]; } MATRIX4;
typedef MATRIX4 *CameraUpdateFn(float *x, float *y, int system, void *context);

typedef struct CameraSystemEntry {
    CameraUpdateFn *update;
    void *context;
} CameraSystemEntry;

typedef struct CameraSystem {
    CameraSystemEntry entries[4];
    int selected;
    MATRIX4 *result;
    float x;
    float y;
} CameraSystem;

typedef struct tCAMERA {
    MATRIX4 matrix;
    unsigned char pad40[0x90 - 0x40];
    CameraSystem systems[2];
    int active_system;
    float fF4;
    float fF8;
    unsigned char padFC[0x114 - 0xFC];
    unsigned char f114;
    unsigned char f115;
} tCAMERA;

typedef struct { tCAMERA *current; } tCAMERA_STATE;
extern tCAMERA_STATE camera_state;
extern int camera_initialized;

extern void CAMERA_SetCurrentCamera__FUi(unsigned int id);
extern void CAMERA_SetFovX__Ff(float fov);
extern void CAMERA_StoreThisFrameLastUpdatedFov__Fv(void);

void CAMERA_Update__Fv(void) {
    unsigned int i;
    int j;
    CameraSystem *system;
    CameraSystemEntry *entry;
    CameraSystem *active;
    tCAMERA *camera;

    for (i = 0; i < (unsigned int)camera_initialized; i++) {
        CAMERA_SetCurrentCamera__FUi(i);
        for (j = 0; j < 2; j++) {
            system = &camera_state.current->systems[j];
            system->x = camera_state.current->fF4;
            system->y = camera_state.current->fF8;
            entry = &system->entries[system->selected];
            if (entry->update)
                system->result = entry->update(&system->x, &system->y, j, entry->context);
            else
                system->result = 0;
        }
        active = &camera_state.current->systems[camera_state.current->active_system];
        camera_state.current->matrix = *active->result;
        camera = camera_state.current;
        camera->f115 = 1;
        camera->f114 = 1;
        CAMERA_SetFovX__Ff(active->x);
        camera_state.current->fF8 = active->y;
        CAMERA_StoreThisFrameLastUpdatedFov__Fv();
    }
}
