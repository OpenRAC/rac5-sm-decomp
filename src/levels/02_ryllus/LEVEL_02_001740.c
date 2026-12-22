/* RAC5 role
 * Symbol: func_001740
 * Name: SetCameraFromMatrix
 * Kind: descriptive
 * Subsystem: Camera / System update
 * Confidence: high
 * Behavior: Fills a camera record from a 4x4 matrix, a blend scale and two
 *   caller values. It copies the whole matrix, sets the weight to 1, copies
 *   the translation row to the position and derives the rotation from the
 *   matrix. It then installs the record as the update data of the given camera
 *   system.
 * Evidence: func_001088 is the body named CAMERA_SetSystemUpdate and stores
 *   the callback and record for the slot. D_00001570 is the address of a
 *   routine in the same module. func_129388 receives the output rotation and
 *   the matrix, whose diagonal it reads to build four floats. The meaning of
 *   the two caller values is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x001740; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x001740 */
typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Matrix matrix;
    float weight;
    float scale;
    unsigned int first;
    unsigned int second;
    float position[3];
    float rotation[4];
} CameraRecord;

extern void func_129388(float *q, float *m);
extern void func_001088(int slot, char *update, CameraRecord *record);
extern char D_00001570[];

static __inline__ void Copy3(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_001740(int slot, unsigned int first, unsigned int second, Matrix *src, CameraRecord *dst, float scale)
{
    dst->matrix = *src;
    dst->first = first;
    dst->weight = 1.0f;
    dst->scale = scale;
    dst->second = second;
    Copy3(dst->position, &src->m[12]);
    func_129388(dst->rotation, src->m);
    func_001088(slot, D_00001570, dst);
}
