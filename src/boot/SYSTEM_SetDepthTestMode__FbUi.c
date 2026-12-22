/* RAC5 role
 * Symbol: SYSTEM_SetDepthTestMode__FbUi
 * Name: SYSTEM_SetDepthTestMode
 * Kind: recovered
 * Subsystem: Graphics / Render state
 * Confidence: high
 * Behavior: Records the depth test enable and mode, then queues the test
 *   register and the depth buffer register in the display list. With the depth
 *   test off, the depth buffer write is masked.
 * Evidence: The boot symbol table names this address. The two values go to
 *   g_STATE, and the dlib_displist_add_data_ul64 calls write registers 0x47
 *   and 0x4E, the graphics chip's test and depth buffer registers.
 * Scope: SCUS_976.15, BOOT 0x01E854C8, one placement
 */

/* USA boot 0x01E854C8, 436 bytes. Same body as the accepted level copies of
 * this function.
 */
typedef struct { unsigned int w[4]; } DLIB_GIFTAG;

typedef struct {
    char pad0[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad[0x54];
    DLIB_DISPLIST *pDlist;
} tDbDlist;

typedef struct {
    unsigned char testEnable;   /* 0x00 */
    char pad01[3];
    unsigned int testMode;      /* 0x04 */
    unsigned char alphaEnable;  /* 0x08 */
    char pad09[3];
    unsigned int alphaRef;      /* 0x0C */
    unsigned char f10;          /* 0x10 */
    unsigned char f11;          /* 0x11 */
    unsigned char f12;          /* 0x12 */
} tSYSTEM_STATE;

typedef struct {
    char pad00[4];
    unsigned int f04;           /* 0x04 */
    char pad08[8];
    unsigned int f10;           /* 0x10 */
} tRenderTarget;

extern tDbDlist db_dlist;               /* 0x01F78B70 */
extern DLIB_GIFTAG g_cntTag;            /* 0x01FD3360 */
extern tSYSTEM_STATE g_STATE;           /* 0x01F78BC8 */
extern tRenderTarget *g_pCurrentRenderTarget; /* 0x01EF6A14 */

extern void dlib_displist_direct_begin(DLIB_DISPLIST *dl);
extern void dlib_displist_direct_end(DLIB_DISPLIST *dl);
extern void dlib_displist_add_data_ul64(DLIB_DISPLIST *dl,
                                        unsigned long data,
                                        unsigned long reg);

void SYSTEM_SetDepthTestMode__FbUi(int enable, unsigned int mode) {
    DLIB_DISPLIST *dl;
    tRenderTarget *rt;
    unsigned int *q;
    unsigned long v;
    unsigned int m;

    g_STATE.testEnable = enable;
    g_STATE.testMode = mode;

    dl = db_dlist.pDlist;
    *(DLIB_GIFTAG *)dl->begin = g_cntTag;
    q = dl->cur;
    q[3] = 0x13000000;
    q[1] = 0;
    q[2] = 0;
    q[0] = 0;
    dl->cur += 4;
    *(unsigned short *)dl->begin = 1;
    dl->begin = dl->cur;
    dl->cur += 4;

    dlib_displist_direct_begin(dl);

    v = (unsigned long)g_STATE.alphaEnable;
    v |= (unsigned long)g_STATE.alphaRef << 1;
    v |= (unsigned long)g_STATE.f10 << 4;
    v |= (unsigned long)g_STATE.f12 << 14;

    dlib_displist_add_data_ul64(dl,
        (v | 0x10000)
            | (g_STATE.testEnable ? ((unsigned long)g_STATE.testMode << 17)
                                  : 0x20000),
        0x47);

    rt = g_pCurrentRenderTarget;
    m = (rt->f10 == 0) ? 0x31 : 2;
    if (g_STATE.testEnable) {
        dlib_displist_add_data_ul64(dl,
            (unsigned long)(rt->f04 >> 13)
                | ((unsigned long)m << 24)
                | ((unsigned long)(g_STATE.f11 ^ 1) << 32),
            0x4E);
    } else {
        dlib_displist_add_data_ul64(dl,
            (unsigned long)(rt->f04 >> 13)
                | ((unsigned long)m << 24)
                | ((unsigned long)0x8000 << 17),
            0x4E);
    }

    dlib_displist_direct_end(dl);
}
