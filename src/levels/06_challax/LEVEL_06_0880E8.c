/* RAC5 role
 * Symbol: func_0880E8
 * Name: DrawSortedSpriteBatches
 * Kind: descriptive
 * Subsystem: Renderer / Transparent sprites
 * Confidence: high
 * Behavior: Draws the collected batches of transparent sprites for one view,
 *   back to front. It transforms the center of every batch, sorts the batches
 *   by depth with an insertion sort, and sets the blending, texture and depth
 *   state. For each batch of the wanted view it sorts up to 455 points by
 *   depth with a radix sort over sixteen buckets, activates the material, and
 *   appends for every point a draw packet that refers to the vertices of its
 *   sprite in the display list.
 * Evidence: The batch table D_00234DE0 and its counter
 *   g_ALPHASORT_nBatchesToRender are filled by LEVEL_01:0x08F380 and its
 *   copies in the other modules, which store the matrix and the view number.
 *   func_11C610 transforms a point, func_09B0E0 and func_09B100 are the
 *   graphics Enable and Disable, func_09C4D8 activates a microcode program and
 *   func_08CE00 a material. The sort keys hold the depth in the upper 22 bits
 *   and the index in the lower ten.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0880E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0880E8 */
#include "ee_helpers.h" /* sha256: 10233a136b16ce7121ad53f6839d0715e759085c8b166cb19bbd432f66530032 */

typedef struct {
    unsigned int word[4];
} Tag;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef union {
    u128 all;
    Vec4 vector;
    struct {
        unsigned long count : 15;
        unsigned long end : 1;
        unsigned long pad : 30;
        unsigned long use_primitive : 1;
        unsigned long primitive : 11;
        unsigned long format : 2;
        unsigned long registers : 4;
        unsigned long names;
    } bits;
} Quadword;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    int pad00;
    char *next;
    char *tag;
} DisplayList;

typedef struct {
    char pad00[0x54];
    DisplayList *current;
} DisplayListState;

typedef struct {
    char pad00[0x84];
    unsigned short texture;
} Material;

typedef struct {
    Vec4 color;
    Vec4 texture;
    Vec4 position;
} Vertex;

typedef struct {
    Vertex corner[3];
} Sprite;

typedef struct {
    Vec4 center;
    unsigned short count;
    char pad12[2];
    Material *material;
    Vec4 *points;
    Sprite *sprites;
} Points;

typedef struct {
    Matrix toScreen;
    Matrix world;
    Points *points;
    unsigned char textureX;
    unsigned char textureY;
    unsigned char view;
    char pad87[9];
} Batch;

#define MAX_POINTS 455

typedef struct {
    unsigned int entry[MAX_POINTS];
} Bucket;

extern DisplayListState db_dlist;
extern Tag g_cntTag;
extern unsigned int g_ALPHASORT_nBatchesToRender;
extern Tag D_001E56D0;
extern Tag D_001FEF10;
extern Bucket D_0022D4C0[17];
extern unsigned short D_00234DA0[17];
extern struct {
    unsigned int *next;
} D_00234DC4;
extern Batch D_00234DE0[];
extern Material D_00246DE0;

extern void func_001228(void);
extern void func_09B0E0(int state);
extern void func_09B100(int state);
extern void func_09B250(int a, int b);
extern void func_09B258(int a, int b);
extern void func_09B260(int a, int b);
extern void func_09B270(float u, float v);
extern void func_09B348(float u, float v);
extern void func_09B378(int a, int b, int c);
extern void func_09B398(int a, int b, int c, int d, int e);
extern int func_09C4D8(int microcode);
extern void func_09CC38(int flag);
extern int func_08CE00(Material *material, unsigned int slot, unsigned int frame, int uploadColor);
extern void func_11B638(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_11C610(Vec4 *out, const Matrix *m, const Vec4 *v);
extern void *memset(void *to, int value, int size);
extern void dlib_displist_qw(DisplayList *list, int address, void *data, int count) __asm__("dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai");
extern void MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void StoreMatrix(Matrix *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void LoadMatrix(const Matrix *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC14ScePspFMatrix4");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

static inline unsigned int DepthKey(float depth, float scale, unsigned int index)
{
    return (index & 0x3FF) | ((0x80000000 - (int)(depth * scale)) & 0xFFFFFC00);
}

static inline void AddToBucket(unsigned int digit, unsigned int entry)
{
    unsigned short *count = &D_00234DA0[digit];
    Bucket *bucket = &D_0022D4C0[digit];

    bucket->entry[*count] = entry;
    ++*count;
}

static inline void AddEntry(unsigned int digit, unsigned int entry)
{
    D_0022D4C0[digit].entry[D_00234DA0[digit]] = entry;
    D_00234DA0[digit]++;
}

static inline void AddCommand(char *next)
{
    unsigned int *word = (unsigned int *)next;

    D_00234DC4.next = word;
    *D_00234DC4.next = 0x01000404;
    *++D_00234DC4.next = 0;
    *++D_00234DC4.next = 0;
}

static inline void Advance(DisplayList *list)
{
    list->tag = list->next;
    list->next += 0x10;
}

static inline void Close(DisplayList *list)
{
    unsigned int size = (list->next - list->tag) >> 4;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void AddReference(DisplayList *list, void *data, unsigned int count)
{
    u128 *tag = (u128 *)list->tag;

    *tag = qpack(0, 0, (unsigned int)data, 0x30000000 | count);
}

void func_0880E8(const Matrix *view, unsigned char which)
{
    Tag constant;
    unsigned int keys[512];
    Matrix saved;
    Quadword work;
    Matrix toView;
    DisplayListState *lists = &db_dlist;
    DisplayList *list = lists->current;

    func_001228();
    func_09C4D8(0xC);
    constant = D_001FEF10;
    dlib_displist_qw(list, 0x15, &constant, 1);
    dlib_displist_qw(list, 3, &D_001E56D0, 1);
    if (g_ALPHASORT_nBatchesToRender != 0) {
        unsigned int i;
        unsigned int m;
        unsigned int n;

        MatrixMode(0);
        StoreMatrix(&saved);
        for (i = 0; i < g_ALPHASORT_nBatchesToRender; i++) {
            Batch *batch = &D_00234DE0[i];

            func_11B638(&toView, &batch->world, view);
            func_11B638(&batch->toScreen, &toView, &saved);
            func_11C610(&work.vector, &batch->toScreen, &batch->points->center);
            keys[i] = DepthKey(work.vector.w, 8192.0f, i);
        }
        for (m = 1; m < g_ALPHASORT_nBatchesToRender; m++) {
            unsigned int key = keys[m];
            unsigned int j = m;

            for (; j > 0 && key < keys[j - 1]; j--)
                keys[j] = keys[j - 1];
            keys[j] = key;
        }
        func_09B100(5);
        MatrixMode(2);
        func_09B250(1, 1);
        func_09B258(0, 1);
        func_09B260(0, 0);
        func_09B0E0(1);
        func_09B0E0(9);
        func_09B0E0(4);
        func_09B0E0(0);
        func_09B378(6, 0xF, 0xFF);
        func_09B0E0(1);
        func_09B270(1.0f, 1.0f);
        func_09B100(10);
        func_09B100(11);
        func_09B100(12);
        func_09B100(13);
        func_09B100(14);
        func_09CC38(0);
        for (n = 0; n < g_ALPHASORT_nBatchesToRender; n++) {
            Batch *batch = &D_00234DE0[keys[n] & 0x3FF];
            unsigned int count;
            unsigned int shift;
            unsigned int pass;
            unsigned int j;

            if (batch->view != which)
                continue;
            func_09B398(0, 2, 3, 0, 0);
            func_09B348(batch->textureX * 0.00390625f, batch->textureY * 0.00390625f);
            memset(D_00234DA0, 0, sizeof(D_00234DA0));
            count = batch->points->count > MAX_POINTS ? MAX_POINTS : batch->points->count;
            for (j = 0; j < count; j++) {
                unsigned int depth;
                unsigned int digit;

                func_11C610(&work.vector, &batch->toScreen, &batch->points->points[j]);
                depth = 0x80000000 - (int)(work.vector.w * 65536.0f);
                digit = (depth >> 12) & 0xF;
                D_0022D4C0[digit].entry[D_00234DA0[digit]] = (j & 0x3FF) | (depth & 0xFFFFFC00);
                D_00234DA0[digit]++;
            }
            shift = 12;
            for (pass = 1; pass < 5; pass++) {
                unsigned int digit;
                unsigned int m;

                for (digit = 0; digit < 16; digit++) {
                    unsigned int k;

                    for (k = 0; k < D_00234DA0[digit]; k++)
                        AddToBucket(16, D_0022D4C0[digit].entry[k]);
                    D_00234DA0[digit] = 0;
                }
                shift += 4;
                for (m = 0; m < D_00234DA0[16]; m++) {
                    unsigned int entry = D_0022D4C0[16].entry[m];
                    unsigned int digit = (entry >> shift) & 0xF;

                    AddEntry(digit, entry);
                }
                D_00234DA0[16] = 0;
            }
            LoadMatrix(&batch->world);
            UpdateMatrix();
            if ((unsigned int)batch->points->material < 0x300) {
                D_00246DE0.texture = (unsigned int)batch->points->material;
                func_08CE00(&D_00246DE0, 0, 0, 1);
            } else {
                func_08CE00(batch->points->material, 0, 0, 1);
            }
            {
                unsigned int j;

                work.all = 0;
                work.bits.count = 3;
                work.bits.end = 1;
                work.bits.use_primitive = 1;
                work.bits.primitive = 0x5B;
                work.bits.registers = 3;
                work.bits.names = 0x412;
                for (j = 0; j < count; j++) {
                    char *next;
                    Sprite *sprite;

                    *(Tag *)list->tag = g_cntTag;
                    next = list->next;
                    AddCommand(next);
                    *++D_00234DC4.next = 0x6C018000;
                    next += 0x10;
                    *(Tag *)next = *(Tag *)&work;
                    next += 0x10;
                    AddCommand(next);
                    *++D_00234DC4.next = 0x6C098001;
                    next += 0x10;
                    lists->current->next = next;
                    Close(list);
                    sprite = &batch->points->sprites[D_0022D4C0[16].entry[j] & 0x3FF];
                    sprite->corner[0].position.w = 1.0f;
                    sprite->corner[1].position.w = 1.0f;
                    sprite->corner[2].position.w = 1.0f;
                    AddReference(list, sprite, 9);
                    Advance(list);
                    *(Tag *)list->tag = g_cntTag;
                    next = list->next;
                    AddCommand(next);
                    *++D_00234DC4.next = 0x17000000;
                    next += 0x10;
                    D_00234DC4.next++;
                    list->next = next;
                    Close(list);
                }
            }
        }
        func_09B0E0(5);
    }
    func_09CC38(1);
}
