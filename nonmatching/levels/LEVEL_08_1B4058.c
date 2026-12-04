/* USA LEVEL_08.REL [0x1B4058, 0x1B4204). GNU EE divpad link has the
 * expected 428 bytes and six differing words from +0x10C. Reopen with
 * evidence for the live ranges of the normalized X and Y components.
 */
typedef struct {
    float x, y, z;
} Vec3;

extern unsigned int func_003480(void);
extern void func_0A5B20(const Vec3 *midpoint, const Vec3 *normal,
                        const Vec3 *half_segment, unsigned int style, unsigned int color);
extern unsigned int D_002E7138;
extern float sqrtf(float);

void func_1B4058(const Vec3 *start, const Vec3 *end)
{
    const Vec3 *view;
    Vec3 half_segment, normal, midpoint;
    float squared;

    half_segment.x = (end->x - start->x) * 0.5f;
    half_segment.y = (end->y - start->y) * 0.5f;
    half_segment.z = (end->z - start->z) * 0.5f;
    view = (const Vec3 *)(func_003480() + 0x20);
    normal.x = half_segment.y * view->z - half_segment.z * view->y;
    normal.y = half_segment.z * view->x - half_segment.x * view->z;
    normal.z = half_segment.x * view->y - half_segment.y * view->x;
    squared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (!(squared < 2.3841858e-7f)) {
        float scale = 0.1f / sqrtf(squared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    }
    midpoint.x = start->x + half_segment.x;
    midpoint.y = start->y + half_segment.y;
    midpoint.z = start->z + half_segment.z;
    func_0A5B20(&midpoint, &normal, &half_segment,
                (D_002E7138 << 16) | 0x78001059u, 0xFF007FFFu);
}
