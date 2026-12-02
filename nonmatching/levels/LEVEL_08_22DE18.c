/* USA LEVEL_08.REL [0x22DE18, 0x22DF04). Pinned GNU EE link has the
 * expected 236 bytes and 28 different words from +0x44. Reopen with a
 * source pattern for the four separately scheduled corner stores.
 */
typedef struct ParticleGroup ParticleGroup;

typedef struct {
    float x, y, z;
    unsigned char pad_0C[0x24];
    float half_width;
    float half_length;
} QuadCenter;

typedef struct {
    float x, z;
} PlaneVector;

typedef struct {
    float height;
    PlaneVector first, second, third, fourth;
    float scale;
} ParticleQuad;

extern char *func_09F6E8(char *count, ParticleGroup *group, int requested);

void func_22DE18(ParticleGroup *group, const QuadCenter *center,
                 const PlaneVector *length_axis, const PlaneVector *width_axis)
{
    int count;
    ParticleQuad *quad = (ParticleQuad *)func_09F6E8((char *)&count, group, 1);

    if (count != 0) {
        float lx = length_axis->x * center->half_length;
        float lz = length_axis->z * center->half_length;
        float wx = width_axis->x * center->half_width;
        float wz = width_axis->z * center->half_width;
        float left_x = center->x - lx;
        float left_z = center->z - lz;
        float right_x = center->x + lx;
        float right_z = center->z + lz;

        quad->fourth.x = right_x + wx;
        quad->fourth.z = right_z + wz;
        quad->second.x = left_x + wx;
        quad->second.z = left_z + wz;
        quad->first.x = left_x - wx;
        quad->first.z = left_z - wz;
        quad->third.x = right_x - wx;
        quad->third.z = right_z - wz;
        quad->scale = 1.0f;
        quad->height = center->y;
    }
}
