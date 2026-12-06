typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG __attribute__((aligned(16)));

typedef struct {
    char pad0[4];
    DLIB_GIFTAG *cur;
    char pad8[4];
    DLIB_GIFTAG *tag;
} DLIB_DISPLIST;

/* The boot caller passes the address of its tag template. Snapshot that tag
 * before updating the list, then copy it to the previous cursor.
 */
void dlib_displist_cnt_giftag_begin__FP13DLIB_DISPLISTG11DLIB_GIFTAG(void *list, DLIB_GIFTAG *tag)
{
    DLIB_DISPLIST *d = list;
    DLIB_GIFTAG value = *tag;
    DLIB_GIFTAG *cur = d->cur;

    d->tag = cur;
    d->cur = cur + 1;
    *cur = value;
}
