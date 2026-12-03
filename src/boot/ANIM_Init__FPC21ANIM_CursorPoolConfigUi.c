/* 0x01E898E0 -- builds the pooled node lists for a set of animation cursor groups and resets the matrix tables. Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/ENGINE/animation/ANIM_Init__FPC21ANIM_CursorPoolConfigUi_LEVEL_01.c (ANIM_Init__FPC21ANIM_CursorPoolConfigUi). */
typedef struct Node Node;
struct Node {
    Node *prev;
    Node *next;
    void *slot;
    int a;
    Node *head;
    int b;
};

typedef struct {
    int size;
    Node *prev;
    Node *next;
} Group;

typedef struct ANIM_CursorPoolConfig {
    int size;
    unsigned int count;
} ANIM_CursorPoolConfig;

typedef struct {
    float m[16];
} Mat;

extern int D_01EF58E8;
extern Group *D_01F7E298;
extern char *boneWorldMatrix;
extern Mat boneWorldMatrixIdent;
extern int g_animSkeletonID;
extern int g_pSkeletonInfo;
extern const char gAnimMemName[];
extern void *MEM_malloc__FUi12MEMAssetTypePcUi(int, int, const char *, int);
extern void *MEM_memalign__FUiUi12MEMAssetTypePcUi(int, int, int, const char *, int);

void ANIM_Init__FPC21ANIM_CursorPoolConfigUi(const ANIM_CursorPoolConfig *specs, unsigned int n)
{
    int i;
    unsigned j;
    Node *head;
    unsigned count;
    int size;
    int prod;
    int step;
    int total;
    Group *g;
    Group *g2;
    int size2;
    Node *h2;
    Node *nd;
    Node *p;
    Node *tail;
    Node *after;
    Node *arr;
    char *block;
    Mat *mm;

    D_01EF58E8 = n;
    D_01F7E298 = MEM_malloc__FUi12MEMAssetTypePcUi(n * 12, 7, gAnimMemName, 0x653);
    total = 0;
    for (i = 0; i < (int)n; i++) {
        g = &D_01F7E298[i];
        size = specs[i].size;
        g->size = size;
        head = (Node *)&g->prev;
        count = specs[i].count;
        head->next = head;
        g->prev = head;
        prod = size * count;
        total += prod;
        arr = MEM_malloc__FUi12MEMAssetTypePcUi(count * 0x18, 7, gAnimMemName, 0x667);
        for (j = 0; j < count; j++) {
            nd = &arr[j];
            nd->a = 0;
            nd->b = 0;
            nd->head = (Node *)&g->prev;
            tail = g->prev;
            after = tail->next;
            nd->prev = tail;
            nd->next = after;
            after->prev = nd;
            tail->next = nd;
        }
    }
    block = MEM_memalign__FUiUi12MEMAssetTypePcUi(0x10, total * 0x70, 7, gAnimMemName, 0x679);
    for (i = 0; i < (int)n; i++) {
        g2 = &D_01F7E298[i];
        size2 = g2->size;
        h2 = (Node *)&g2->prev;
        for (p = h2->next; p != h2; p = p->next) {
            *(char **)((char *)p + 8) = block;
            block += size2 * 0x70;
        }
    }
    for (i = 0; i < 0x80; i++) {
        *(float *)(boneWorldMatrix + i * 64 + 0) = 1.0f;
        *(float *)(boneWorldMatrix + i * 64 + 4) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 8) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 12) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 16) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 20) = 1.0f;
        *(float *)(boneWorldMatrix + i * 64 + 24) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 28) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 32) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 36) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 40) = 1.0f;
        *(float *)(boneWorldMatrix + i * 64 + 44) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 48) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 52) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 56) = 0.0f;
        *(float *)(boneWorldMatrix + i * 64 + 60) = 1.0f;
    }
    mm = &boneWorldMatrixIdent;
    g_animSkeletonID = 0;
    mm->m[0] = 1.0f;
    g_pSkeletonInfo = 0;
    mm->m[1] = 0.0f;
    mm->m[2] = 0.0f;
    mm->m[3] = 0.0f;
    mm->m[4] = 0.0f;
    mm->m[5] = 1.0f;
    mm->m[6] = 0.0f;
    mm->m[7] = 0.0f;
    mm->m[8] = 0.0f;
    mm->m[9] = 0.0f;
    mm->m[10] = 1.0f;
    mm->m[11] = 0.0f;
    mm->m[12] = 0.0f;
    mm->m[13] = 0.0f;
    mm->m[14] = 0.0f;
    mm->m[15] = 1.0f;
}
