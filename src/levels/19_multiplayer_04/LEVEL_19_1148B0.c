/* RAC5 role
 * Symbol: func_1148B0
 * Name: QueueTransformSlot
 * Kind: descriptive
 * Subsystem: Rendering / Transform queue
 * Confidence: medium
 * Behavior: Copies a matrix and a handle into the next of ten slots, marks
 *   the slot as used and advances the count. When the third argument is not 0
 *   the slot number is also stored in a small table indexed by the handle.
 *   Returns the slot number, or 0xFABCED00 when all ten slots are taken.
 * Evidence: D_002DFAE0 is the count, D_002DF808 the slot table with a stride
 *   of 72 bytes and D_002DFAD8 the table indexed by the handle. The caller at
 *   0x1788F8 passes an object, a handle from its record and 1. What reads the
 *   slots later is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1148B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1148B0 */
typedef struct Matrix {
    float right[4];
    float up[4];
    float front[4];
    float pos[4];
} Matrix;

typedef struct Slot {
    Matrix matrix;
    int handle;
    unsigned char used;
    char pad45[3];
} Slot;

extern unsigned int D_002DFAE0;
extern Slot D_002DF808[10];
extern unsigned int D_002DFAD8[2];

static __inline__ void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->front[0] = s->front[0];
    d->front[1] = s->front[1];
    d->front[2] = s->front[2];
    d->front[3] = s->front[3];
    d->right[0] = s->right[0];
    d->right[1] = s->right[1];
    d->right[2] = s->right[2];
    d->right[3] = s->right[3];
    d->up[0] = s->up[0];
    d->up[1] = s->up[1];
    d->up[2] = s->up[2];
    d->up[3] = s->up[3];
    d->pos[0] = s->pos[0];
    d->pos[1] = s->pos[1];
    d->pos[2] = s->pos[2];
    d->pos[3] = s->pos[3];
}

unsigned int func_1148B0(const Matrix *matrix, int handle, int remember)
{
    unsigned int index = D_002DFAE0;

    if (index >= 10)
        return 0xFABCED00;
    CopyMatrix(&D_002DF808[index].matrix, matrix);
    D_002DF808[index].handle = handle;
    D_002DF808[index].used = 1;
    if (remember)
        D_002DFAD8[handle] = index;
    return D_002DFAE0++;
}
