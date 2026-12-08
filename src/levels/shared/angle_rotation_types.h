typedef struct {
    float x, y, z, w;
} Quaternion;

extern const float ROTATION_AXIS[];
extern float floorf(float value);
extern void BUILD_ROTATION(Quaternion *out, const float *axis, float angle);
extern char *ORIENTATION_ENTRY(int index);
extern void COMBINE_ROTATION(Quaternion *out, Quaternion *a, Quaternion *b);
