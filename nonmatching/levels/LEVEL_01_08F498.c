/* RAC5 role
 * Symbol: func_08F498
 * Name: DrawSortedSpriteBatches
 * Kind: descriptive
 * Subsystem: Renderer / Transparent sprites
 * Confidence: high
 * Behavior: Draws the collected batches of transparent sprites for one
 *   view, back to front. It transforms the center of every batch, sorts the
 *   batches by depth with an insertion sort, and sets the blending, texture
 *   and depth state. For each batch of the wanted view it sorts up to 455
 *   points by depth with a radix sort over sixteen buckets, activates the
 *   material, and appends for every point a draw packet that refers to the
 *   vertices of its sprite in the display list.
 * Evidence: The batch table D_00248060 and its counter
 *   g_ALPHASORT_nBatchesToRender are filled by LEVEL_01_08F380, which
 *   copies the matrix and the view number. func_126100 transforms a point,
 *   func_0A0908 and func_0A0928 are the graphics Enable and Disable,
 *   func_0A1D08 activates a microcode program and func_0941B0 a material.
 *   The sort keys hold the depth in the upper 22 bits and the index in the
 *   lower ten.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x08F498; 20 USA placements
 */

/* USA LEVEL_01.REL:0x08F498, 2340 bytes, 20 placements; measured 23 December 2026.
 * Profile prodg2953, assembler r5900-loop6, options -fopt-stack -g
 * -mno-check-zero-division.
 * Compiled 2292 bytes; 407 differing words by position, 170 after alignment; first
 * difference +0x0. No matching credit.
 * Remaining difference: the 128-bit reference tag of each sprite packet (blocker 16). Every
 * other statement is settled; the order of two spill slots (0x8AC and 0x8B0) follows from
 * the operands of that block.
 * Reopen when a primitive for the 128-bit packing of matching-blockers.md, blocker 16, is
 * accepted.
 */
/* LEVEL_01:0x08F498 -- draws the collected batches of transparent sprites back to front: sorts the batches by depth, sorts the points of every batch with a radix sort on their depth, and appends one draw packet for each point to the display list. */
typedef unsigned int u128 __attribute__((mode(TI)));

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
extern Tag D_001F67D0;
extern Tag D_00210090;
extern Bucket D_00240740[17];
extern unsigned short D_00248020[17];
extern struct {
    unsigned int *next;
} D_00248044;
extern Batch D_00248060[];
extern Material D_0025A060;

extern void func_001228(void);
extern void func_0A0908(int state);
extern void func_0A0928(int state);
extern void func_0A0A80(int a, int b);
extern void func_0A0A88(int a, int b);
extern void func_0A0A90(int a, int b);
extern void func_0A0AA0(float u, float v);
extern void func_0A0B78(float u, float v);
extern void func_0A0BA8(int a, int b, int c);
extern void func_0A0BC8(int a, int b, int c, int d, int e);
extern int func_0A1D08(int microcode);
extern void func_0A2468(int flag);
extern int func_0941B0(Material *material, unsigned int slot, unsigned int frame, int uploadColor);
extern void func_125128(Matrix *out, const Matrix *a, const Matrix *b);
extern void func_126100(Vec4 *out, const Matrix *m, const Vec4 *v);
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
    unsigned short *count = &D_00248020[digit];
    Bucket *bucket = &D_00240740[digit];

    bucket->entry[*count] = entry;
    ++*count;
}

static inline void AddEntry(unsigned int digit, unsigned int entry)
{
    D_00240740[digit].entry[D_00248020[digit]] = entry;
    D_00248020[digit]++;
}

static inline void AddCommand(char *next)
{
    D_00248044.next = (unsigned int *)next;
    *D_00248044.next = 0x01000404;
    *++D_00248044.next = 0;
    *++D_00248044.next = 0;
}

static inline void Close(DisplayList *list)
{
    int size = (list->next - list->tag) >> 4;

    *(unsigned short *)list->tag = size - 1;
    list->tag = list->next;
    list->next += 0x10;
}

static inline void AddReference(DisplayList *list, void *data, unsigned int count)
{
    unsigned int *tag = (unsigned int *)list->tag;

    tag[0] = 0x30000000 | count;
    tag[1] = (unsigned int)data;
    tag[2] = 0;
    tag[3] = 0;
}

void func_08F498(const Matrix *view, unsigned char which)
{
    Tag constant;
    unsigned int keys[512];
    Matrix saved;
    Quadword work;
    Matrix toView;
    DisplayListState *lists = &db_dlist;
    DisplayList *list = lists->current;

    func_001228();
    func_0A1D08(0xC);
    constant = D_00210090;
    dlib_displist_qw(list, 0x15, &constant, 1);
    dlib_displist_qw(list, 3, &D_001F67D0, 1);
    if (g_ALPHASORT_nBatchesToRender != 0) {
        unsigned int i;
        unsigned int m;
        unsigned int n;

        MatrixMode(0);
        StoreMatrix(&saved);
        for (i = 0; i < g_ALPHASORT_nBatchesToRender; i++) {
            Batch *batch = &D_00248060[i];

            func_125128(&toView, &batch->world, view);
            func_125128(&batch->toScreen, &toView, &saved);
            func_126100(&work.vector, &batch->toScreen, &batch->points->center);
            keys[i] = DepthKey(work.vector.w, 8192.0f, i);
        }
        for (m = 1; m < g_ALPHASORT_nBatchesToRender; m++) {
            unsigned int key = keys[m];
            unsigned int j = m;

            while (j > 0 && key < keys[j - 1]) {
                keys[j] = keys[j - 1];
                j--;
            }
            keys[j] = key;
        }
        func_0A0928(5);
        MatrixMode(2);
        func_0A0A80(1, 1);
        func_0A0A88(0, 1);
        func_0A0A90(0, 0);
        func_0A0908(1);
        func_0A0908(9);
        func_0A0908(4);
        func_0A0908(0);
        func_0A0BA8(6, 0xF, 0xFF);
        func_0A0908(1);
        func_0A0AA0(1.0f, 1.0f);
        func_0A0928(10);
        func_0A0928(11);
        func_0A0928(12);
        func_0A0928(13);
        func_0A0928(14);
        func_0A2468(0);
        for (n = 0; n < g_ALPHASORT_nBatchesToRender; n++) {
            Batch *batch = &D_00248060[keys[n] & 0x3FF];
            unsigned int count;
            unsigned int shift;
            unsigned int pass;
            unsigned int j;

            if (batch->view != which)
                continue;
            count = MAX_POINTS;
            func_0A0BC8(0, 2, 3, 0, 0);
            func_0A0B78(batch->textureX * 0.00390625f, batch->textureY * 0.00390625f);
            memset(D_00248020, 0, sizeof(D_00248020));
            if (batch->points->count <= MAX_POINTS)
                count = batch->points->count;
            for (j = 0; j < count; j++) {
                unsigned int depth;
                unsigned int digit;

                func_126100(&work.vector, &batch->toScreen, &batch->points->points[j]);
                depth = 0x80000000 - (int)(work.vector.w * 65536.0f);
                digit = (depth >> 12) & 0xF;
                D_00240740[digit].entry[D_00248020[digit]] = (j & 0x3FF) | (depth & 0xFFFFFC00);
                D_00248020[digit]++;
            }
            shift = 12;
            for (pass = 1; pass < 5; pass++) {
                unsigned int digit;
                unsigned int m;

                for (digit = 0; digit < 16; digit++) {
                    unsigned int k;

                    for (k = 0; k < D_00248020[digit]; k++)
                        AddToBucket(16, D_00240740[digit].entry[k]);
                    D_00248020[digit] = 0;
                }
                shift += 4;
                for (m = 0; m < D_00248020[16]; m++) {
                    unsigned int entry = D_00240740[16].entry[m];

                    AddEntry((entry >> shift) & 0xF, entry);
                }
                D_00248020[16] = 0;
            }
            LoadMatrix(&batch->world);
            UpdateMatrix();
            if ((unsigned int)batch->points->material < 0x300) {
                D_0025A060.texture = (unsigned int)batch->points->material;
                func_0941B0(&D_0025A060, 0, 0, 1);
            } else {
                func_0941B0(batch->points->material, 0, 0, 1);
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
                    *++D_00248044.next = 0x6C018000;
                    next += 0x10;
                    *(Tag *)next = *(Tag *)&work;
                    next += 0x10;
                    AddCommand(next);
                    *++D_00248044.next = 0x6C098001;
                    next += 0x10;
                    lists->current->next = next;
                    Close(list);
                    sprite = &batch->points->sprites[D_00240740[16].entry[j] & 0x3FF];
                    sprite->corner[0].position.w = 1.0f;
                    sprite->corner[1].position.w = 1.0f;
                    sprite->corner[2].position.w = 1.0f;
                    AddReference(list, sprite, 9);
                    list->tag = list->next;
                    list->next += 0x10;
                    *(Tag *)list->tag = g_cntTag;
                    next = list->next;
                    AddCommand(next);
                    *++D_00248044.next = 0x17000000;
                    next += 0x10;
                    D_00248044.next++;
                    list->next = next;
                    Close(list);
                }
            }
        }
        func_0A0908(5);
    }
    func_0A2468(1);
}
