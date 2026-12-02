/* USA LEVEL_06.REL [0x186408, 0x1864EC).
 * MedicBot tests the current point against its override volume first.
 * The default volume also requires the linked-state guard and XZ range test.
 * Adapted from src/levels/06_challax/LEVEL_06_16D9D0.c with the MedicBot
 * override at +0x4C. HeavyTorso01's +0x48 variant differs at word +0x20
 * in the same-module comparison.
 *
 * The pinned -O2 -G0 link reproduces all 228 bytes, with zero differences.
 * The four-float point copy and the volume predicate use the original
 * local call sites. Review their declarations with the independently
 * linked HeavyTorso01 controls before running the complete USA gate.
 */

typedef struct {
    char pad00[0x15A];
    unsigned char flag;
} LinkedInfo;

typedef struct {
    char pad00[0x58];
    LinkedInfo *info;
} LinkedObject;

typedef struct TriggerVolume TriggerVolume;

typedef struct {
    char pad00[0x2C];
    LinkedObject *linked;
    TriggerVolume *volume;
    float range;
    char pad38[0x14];
    TriggerVolume *overrideVolume;
    unsigned char checkLinked;
} MedicConfig;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x18];
    MedicConfig *config;
} MedicBot;

extern void func_018B30(float point[4]);
extern int func_07D818(const TriggerVolume *volume, const float *point);

static __inline__ void Sub(float *d, const float *a, const float *b)
{
    d[0] = a[0] - b[0];
    d[1] = a[1] - b[1];
    d[2] = a[2] - b[2];
}

int func_186408(MedicBot *object)
{
    float point[4];
    float d[3];
    MedicConfig *config;

    config = object->config;
    func_018B30(point);
    if (config->overrideVolume != 0 &&
        func_07D818(config->overrideVolume, point) != 0)
        return 1;

    if (config->checkLinked == 0 || config->linked->info->flag != 0) {
        if (func_07D818(config->volume, point) != 0) {
            Sub(d, point, object->pos);
            if (config->range * config->range < d[0] * d[0] + d[2] * d[2])
                return 0;
            return 1;
        }
    }
    return 0;
}
