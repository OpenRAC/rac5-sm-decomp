/* Build the display-list prelude shared by the layer renderer.
 * Adapted from this repository's LEVEL_01:0x099810 retained source.
 */
/* USA boot. The pinned route links 288 of 292 bytes and first differs at
 * +0xAC. Reopen with a measured compiler form that materializes the same
 * full-width zero in a register.
 */
typedef unsigned int DrawQuadword __attribute__((mode(TI), aligned(16)));

typedef struct DrawGifTag {
    unsigned short loop_count;
    unsigned short flags;
    unsigned int words[3];
} DrawGifTag;

typedef union DrawTagValue {
    DrawGifTag tag;
    DrawQuadword bits;
} DrawTagValue;

typedef struct DrawDisplayList {
    unsigned int unknown_00;
    unsigned int *write;
    DrawGifTag *direct_tag;
} DrawDisplayList;

extern DrawDisplayList *display_list_current;
extern DrawGifTag g_cntTag;
extern const DrawGifTag D_01F1E7E8;
extern const float g_identityMatrix[16];

extern void dlib_displist_direct_begin__FP13DLIB_DISPLIST(DrawDisplayList *list);
extern void dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(DrawDisplayList *list, unsigned long value, unsigned long address);
extern void dlib_displist_direct_end__FP13DLIB_DISPLIST(DrawDisplayList *list);
extern void SYSTEM_SetDepthTestMode__FbUi(int enabled, unsigned int mode);
extern void SYSTEM_SetAlphaTestMode__FbUcUi(int enabled, unsigned char method, unsigned int reference);
extern void SYSTEM_SetDepthWrite__Fb(int enabled);
extern void SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(int type, const void *matrix);

void func_01E79380(int mode, unsigned int context)
{
    DrawDisplayList *list = display_list_current;
    DrawTagValue data;
    unsigned int *write;

    dlib_displist_direct_begin__FP13DLIB_DISPLIST(list);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 0x48, 0x42);
    dlib_displist_add_data_ul64__FP13DLIB_DISPLISTUlUl(list, 5, 8);
    dlib_displist_direct_end__FP13DLIB_DISPLIST(list);

    data.tag = D_01F1E7E8;
    *list->direct_tag = g_cntTag;
    *(DrawQuadword *)list->write = 0;
    list->write[3] = 0x6C010015;
    *(DrawQuadword *)(list->write + 4) = data.bits;
    list->direct_tag->loop_count = 2;
    write = list->write;
    list->write = write + 12;
    list->direct_tag = (DrawGifTag *)(write + 8);

    SYSTEM_SetDepthTestMode__FbUi(1, 2);
    SYSTEM_SetAlphaTestMode__FbUcUi(1, 0, 6);
    SYSTEM_SetDepthWrite__Fb(0);
    SetMatrix__Q34scee3Psp2GuQ44scee3Psp2Gu11EMatrixTypePC14ScePspFMatrix4(2, g_identityMatrix);
}
