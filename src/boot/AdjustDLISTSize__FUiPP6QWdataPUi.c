/* US boot AdjustDLISTSize.
 * Derived from the retained C. Use 32-bit byte-address arithmetic for the
 * two reaches into the paired buffer, preserving the EE's unsigned wrap.
 */
typedef struct QWdata { unsigned int words[4]; } QWdata;
typedef struct { unsigned char bytes[0x28]; } DLIB_DISPLIST;
typedef struct {
    DLIB_DISPLIST lists[2];
    unsigned int index;
    DLIB_DISPLIST *current;
} DB_DISPLIST;
extern DB_DISPLIST db_dlist;
extern QWdata *g_dlibBuffer;
extern int g_dlibBufferSize;
extern int customGsSyncPath__FiUs(int, unsigned short);
extern void dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi(DLIB_DISPLIST *, QWdata *, unsigned int);
extern void dlib_displist_clear__FP13DLIB_DISPLIST(DLIB_DISPLIST *);

void AdjustDLISTSize__FUiPP6QWdataPUi(unsigned int size, QWdata **out_ptr, unsigned int *out_count)
{
    if (size == 0)
        size = g_dlibBufferSize;
    while (customGsSyncPath__FiUs(1, 0)) {
    }
    dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi(&db_dlist.lists[0], g_dlibBuffer, size);
    dlib_displist_init__FP13DLIB_DISPLISTP6QWdataUi(&db_dlist.lists[1], (QWdata *)((unsigned int)g_dlibBuffer + size * 16), size);
    db_dlist.index = 0;
    db_dlist.current = &db_dlist.lists[0];
    dlib_displist_clear__FP13DLIB_DISPLIST(&db_dlist.lists[0]);
    if (out_ptr != 0)
        *out_ptr = (QWdata *)((unsigned int)g_dlibBuffer + size * 32);
    if (out_count != 0)
        *out_count = ((unsigned int)g_dlibBufferSize * 2 - size) * 16;
}
