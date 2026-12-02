/* The cache occupies the unused tail of the paired display-list buffers.
 * AdjustDLISTSize writes a separate count on allocation. Retail keeps the
 * pointer and discards that count.
 */
typedef struct QWdata QWdata;

extern unsigned int G_buffer_cache_size;
extern QWdata *G_buffer_cache_ptr;
extern int g_dlibBufferSize;
extern void AdjustDLISTSize__FUiPP6QWdataPUi(unsigned int, QWdata **, unsigned int *);

void UpdateBufferCacheState__Fv(void)
{
    unsigned int size = G_buffer_cache_size;

    if (size != 0 && G_buffer_cache_ptr == 0) {
        QWdata *buffer;
        unsigned int count;
        unsigned int cache_blocks = (size + 15) >> 4;

        AdjustDLISTSize__FUiPP6QWdataPUi(((unsigned int)g_dlibBufferSize * 2 - cache_blocks) >> 1,
                                       &buffer, &count);
        G_buffer_cache_ptr = buffer;
        return;
    }
    if (G_buffer_cache_size == 0 && G_buffer_cache_ptr != 0) {
        AdjustDLISTSize__FUiPP6QWdataPUi(0, 0, 0);
        G_buffer_cache_ptr = 0;
    }
}
