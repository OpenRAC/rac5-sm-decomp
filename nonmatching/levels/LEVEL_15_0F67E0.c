/* Provisional C reconstruction.
 * LEVEL_15.REL 0x0F67E0 1332/1320 bytes, first differing word +0x8, 301 differing words, LEVEL_21.REL 0x0F67E0 1332/1320 bytes, first differing word +0x8, 301 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Resolve the inferred adjacent BSS bindings and inspect prologue and factor-stack liveness. Both measured C placements pass the named-import check.
 */

typedef struct GcsSource GcsSource;

typedef struct {
    float lane[4];
} GcsVector;

struct GcsSource {
    char pad00[0xC];
    int (*read)(GcsVector *, GcsSource *);
};

typedef struct GcsNode {
    struct GcsNode *next;
    int state;
    char pad08[4];
    GcsSource *source;
} GcsNode;

typedef struct {
    char pad00[0x34];
    GcsNode *nodes;
} GcsEntry;

typedef struct {
    GcsEntry *entries;
    unsigned int count;
} GcsEntryList;

typedef struct {
    char pad00[0x14];
    GcsVector factor;
} GcsSettings;

typedef struct {
    char pad00[0x4415C];
    unsigned short *offsets;
    unsigned int item_count;
    unsigned int total_count;
    char pad44168[4];
    GcsSettings *settings;
} GcsState;

extern GcsEntryList D_002A8B5C;
extern GcsState D_002A8B58;
extern GcsVector D_002ECC94;
extern GcsVector D_002ECC04[8];
extern const GcsVector D_0016F288[8];
extern char D_0016F170[];
extern int D_0016EF70;
extern unsigned char D_001790B0[];
extern int func_0FA730(float *);
extern int func_022148(void);
extern int func_0214A0(int, int);
extern void *func_0D4FE0(unsigned int, int, char *, unsigned int);

static __inline__ GcsNode *source_node(GcsNode *node)
{
    while (node && node->state != 1) {
        if (node->state == 0) {
            return node;
        }
        node = node->next;
    }
    return 0;
}

static __inline__ void add_vector(GcsVector *sum, const GcsVector *value)
{
    sum->lane[0] += value->lane[0];
    sum->lane[1] += value->lane[1];
    sum->lane[2] += value->lane[2];
    sum->lane[3] += value->lane[3];
}

static __inline__ float reciprocal(float value)
{
    return value <= 0.0f ? 0.0f : 1.0f / value;
}

void func_0F67E0(void)
{
    GcsEntry *first = D_002A8B5C.entries;
    unsigned int count = D_002A8B5C.count;
    GcsEntry *end = first + count;
    GcsEntry *entry;
    GcsVector sum;
    GcsVector sample, factor, inverse;
    GcsSettings *settings;
    unsigned int total = 0;
    unsigned int separate;
    float first_factor;
    int i;

    sum.lane[0] = 0.0f;
    sum.lane[1] = 0.0f;
    sum.lane[2] = 0.0f;
    sum.lane[3] = 0.0f;

    for (entry = first; entry != end; ++entry) {
        GcsNode *node = source_node(entry->nodes);
        if (node) {
            GcsSource *source = node->source;
            total += source->read(&sample, source);
            add_vector(&sum, &sample);
        }
    }
    separate = func_0FA730(sample.lane);
    add_vector(&sum, &sample);
    first_factor = D_002A8B58.settings->factor.lane[0];
    if (func_022148()) {
        first_factor *= 10.0f;
    }
    settings = D_002A8B58.settings;
    factor = settings->factor;
    factor.lane[0] = first_factor == 0.0f ? sum.lane[0] : first_factor;
    if (factor.lane[1] == 0.0f) {
        factor.lane[1] = sum.lane[1];
    }
    if (factor.lane[2] == 0.0f) {
        factor.lane[2] = sum.lane[2];
    }
    if (factor.lane[3] == 0.0f) {
        factor.lane[3] = sum.lane[3];
    }
    inverse.lane[0] = reciprocal(sum.lane[0]);
    inverse.lane[1] = reciprocal(sum.lane[1]);
    inverse.lane[2] = reciprocal(sum.lane[2]);
    inverse.lane[3] = reciprocal(sum.lane[3]);
    D_002ECC94.lane[0] = factor.lane[0] * inverse.lane[0];
    D_002ECC94.lane[1] = factor.lane[1] * inverse.lane[1];
    D_002ECC94.lane[2] = factor.lane[2] * inverse.lane[2];
    D_002ECC94.lane[3] = factor.lane[3] * inverse.lane[3];
    for (i = 0; i < 8; ++i) {
        D_002ECC04[i].lane[0] = D_0016F288[i].lane[0] * D_002ECC94.lane[0];
        D_002ECC04[i].lane[1] = D_0016F288[i].lane[1] * D_002ECC94.lane[1];
        D_002ECC04[i].lane[2] = D_0016F288[i].lane[2] * D_002ECC94.lane[2];
        D_002ECC04[i].lane[3] = D_0016F288[i].lane[3] * D_002ECC94.lane[3];
        D_002ECC04[i].lane[0] /= first_factor;
    }
    D_002A8B58.total_count = total + separate;
    D_002A8B58.offsets = func_0D4FE0(count * sizeof(unsigned short), 0, D_0016F170, 0x54C);
    total = 0;
    for (entry = first; entry != end; ++entry) {
        GcsNode *node;

        D_002A8B58.offsets[entry - first] = total;
        node = source_node(entry->nodes);
        if (node) {
            GcsVector output;
            GcsSource *source = node->source;
            total += source->read(&output, source);
        }
    }
    D_002A8B58.item_count = total;
    if (D_0016EF70 == 15 && func_0214A0(0x78, 5) == 0) {
        D_001790B0[0xD] = 1;
        D_001790B0[9] = 0;
        return;
    }
    if (D_0016EF70 == 21 && func_0214A0(0x7A, 2) == 0) {
        D_001790B0[0xE] = 1;
        D_001790B0[0xA] = 0;
    }
}
