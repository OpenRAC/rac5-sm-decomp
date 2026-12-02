/* Reconstructed from the USA multiplayer camera system update. */
struct CameraMatrix {
    float elements[4][4];
};

struct CameraUpdateRecord {
    struct CameraMatrix *matrix;
    float heading;
    float angle;
    struct CameraMatrix cached_matrix;
    char pad_4C[8];
    int camera_index;
};

extern struct CameraMatrix *func_002C00(float *heading, float *angle, int system,
                                       long long camera_index);
extern struct CameraMatrix *func_000F70(float *heading, float *angle, int system,
                                        struct CameraUpdateRecord *record);

struct CameraMatrix *func_116A60(float *heading, float *angle, int system,
                                 struct CameraUpdateRecord *record)
{
    record->angle = 0.5497787594795227f;
    record->cached_matrix = *func_002C00(heading, angle, system, record->camera_index);
    return func_000F70(heading, angle, system, record);
}

/* At -O2 -G0, the pinned compiler links 240 bytes at every placement.
 * LEVEL_18 and LEVEL_20 differ only at the two local calls, from +0x38.
 * The strict resolver links all five when given the reviewed target pairs.
 * Reopen after reconciling the callback and helper declarations and
 * integrating the placement-specific local call bindings.
 */
