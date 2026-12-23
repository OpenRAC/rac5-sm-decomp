/* RAC5 role
 * Symbol: func_01E79380
 * Name: DRAW_BeginMeshBatch
 * Kind: descriptive
 * Subsystem: Graphics / Display list
 * Confidence: medium
 * Behavior: Prepares the graphics state for a batch of meshes. It queues two
 *   graphics register values (0x48 for register 0x42 and 5 for register 8),
 *   appends a packet that carries one constant quadword, enables the depth
 *   test and the alpha test, turns depth writes off and sets the identity
 *   matrix for slot 2.
 * Evidence: DRAW_Render__F10DRAW_LayerT0Ui calls this function before it
 *   draws the meshes of a layer range and passes a mode and a context that are
 *   not read. SYSTEM_SetDepthTestMode__FbUi, SYSTEM_SetAlphaTestMode__FbUcUi
 *   and SYSTEM_SetDepthWrite__Fb are the named state functions. The use of the
 *   quadword D_01F1E7E8, four times 1.0, by the receiving program is not
 *   established.
 * Scope: SCUS_976.15, BOOT 0x01E79380, one placement
 */

/* USA boot 0x01E79380, 292 bytes. */
typedef unsigned int QW __attribute__((mode(TI)));
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    int opaque_0;
    unsigned int *cursor;
    DLIB_GIFTAG *tag;
} DLIB_DISPLIST;

typedef struct {
    float m[16];
} Matrix4;

extern DLIB_DISPLIST *display_list_current;
extern DLIB_GIFTAG g_cntTag;
extern const DLIB_GIFTAG D_01F1E7E8;
extern const Matrix4 g_identityMatrix;

extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DLIB_DISPLIST *, unsigned long, unsigned long);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DLIB_DISPLIST *);
extern void SYSTEM_SetDepthTestMode__FbUi(int, unsigned int);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int, int, unsigned int);
extern void SYSTEM_SetDepthWrite__Fb(int);
extern void SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(int, const Matrix4 *);

void func_01E79380(int mode, unsigned int context)
{
    DLIB_DISPLIST *list = display_list_current;
    DLIB_GIFTAG quad;

    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x48, 0x42);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 5, 8);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);
    quad = D_01F1E7E8;
    *list->tag = g_cntTag;
    *(QW *)list->cursor = 0;
    list->cursor[3] = 0x6C010015;
    *(QW *)(list->cursor + 4) = *(QW *)&quad;
    *(unsigned short *)list->tag = 2;
    list->cursor += 8;
    list->tag = (DLIB_GIFTAG *)list->cursor;
    list->cursor += 4;
    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 6);
    SYSTEM_SetDepthWrite__Fb(0);
    SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(2, &g_identityMatrix);
}
