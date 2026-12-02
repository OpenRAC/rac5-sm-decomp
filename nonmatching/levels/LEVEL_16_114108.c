/* LEVEL_16.REL USA 0x114108.
 * Isolated pinned route, GNU EE assembler. 236/256 linked bytes, 64 unequal words, first +0x0.
 * Reconcile the queue and result contract with its reader and caller and determine the original matrix copy lifetimes.
 */
typedef struct {
    float matrix[16];
    int handle;
    unsigned char used;
    char pad45[3];
} Record;

extern unsigned int D_002DF960;
extern Record D_002DF688[10];
extern unsigned int D_002DF958[2];

int func_114108(const float *matrix, int handle, int map_handle)
{
    unsigned int index = D_002DF960;
    Record *record;

    if (index >= 10)
        return (int)0xFABCED00u;

    record = &D_002DF688[index];
    record->matrix[8] = matrix[8];
    record->matrix[9] = matrix[9];
    record->matrix[10] = matrix[10];
    record->matrix[11] = matrix[11];
    record->matrix[0] = matrix[0];
    record->matrix[1] = matrix[1];
    record->matrix[2] = matrix[2];
    record->matrix[3] = matrix[3];
    record->matrix[4] = matrix[4];
    record->matrix[5] = matrix[5];
    record->matrix[6] = matrix[6];
    record->matrix[7] = matrix[7];
    record->matrix[12] = matrix[12];
    record->matrix[13] = matrix[13];
    record->matrix[14] = matrix[14];
    record->matrix[15] = matrix[15];
    record->handle = handle;
    record->used = 1;
    if (map_handle != 0)
        D_002DF958[handle] = index;

    return D_002DF960++;
}
