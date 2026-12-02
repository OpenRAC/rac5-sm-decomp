/* Retained reconstruction for LEVEL_02.REL [0x16D728, 0x16DA3C).
 *
 * The pinned SN link emitted 828 of 788 bytes. 194 words differ. First difference +0x4.
 *
 * Receives five GPR inputs and radius in f12. Returns the placement result in v0. The
 * related accepted function uses a different angular clearance and result update.
 *
 * Review the fourth component read by 033F80 and compare the exact candidate-loop branch
 * shape against the accepted sibling at 167F58.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char *object;
    unsigned char *limits;
} Entry;

extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_16E138(const void *, const void *);
extern int func_0346E8(void *, void *);
extern unsigned char func_033F80(unsigned char *, float *, int, int);

#define WRAP_ANGLE(angle) \
    do { \
        (angle) = fmodf((angle), 6.28318548f); \
        if ((angle) < -3.14159274f) \
            (angle) += 6.28318548f; \
        else if ((angle) >= 3.14159274f) \
            (angle) -= 6.28318548f; \
    } while (0)

int func_16D728(Entry *entry, float *angles, unsigned int count,
                 unsigned int self, const Vec4 *center, float radius)
{
    float candidates[16], occupied[8];
    float base = angles[self];
    float spacing = 0.52359879f;
    unsigned int used = 0, n, i, k;

    for (i = 0; i < count; ++i) {
        if (i != self) {
            float diff = angles[i] - base;
            float plus = diff + spacing;
            float minus = diff - spacing;
            WRAP_ANGLE(plus);
            candidates[used * 2] = plus;
            WRAP_ANGLE(minus);
            candidates[used * 2 + 1] = minus;
            WRAP_ANGLE(diff);
            occupied[used++] = diff;
        }
    }

    n = used * 2;
    qsort(candidates, n, sizeof(float), func_16E138);
    for (i = 0; i < n; ++i) {
        for (k = 0; k < used; ++k) {
            if (__builtin_fabsf(occupied[k] - candidates[i]) < spacing)
                break;
        }
        if (k == used) {
            float angle = candidates[i] + base;
            Vec4 point;
            /* The retail path writes only the spatial components. */
            point.x = center->x + radius * cosf(angle);
            point.y = center->y;
            point.z = center->z + radius * sinf(angle);
            if (func_0346E8(entry->limits, &point)) {
                angles[self] = angle;
                func_033F80(entry->limits, &point.x, (int)(entry->object + 0x30), 0);
                return 1;
            }
        }
    }

    return 0;
}
