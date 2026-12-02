/* USA LEVEL_16.REL at 0x185D08. Clears the entry list and registers the object bounds with the collision pool.
 * Measured with pinned / gnu-ee-trial and the default compiler flags.
 * Isolated link produces 336 of 336 bytes with 37 differing words. First difference at +0x30.
 * Recover the vector helper layout and check its caller and callee contracts across the campaign and multiplayer variants.
 */

typedef struct {
    unsigned char pad[0x38];
    int ids[2];
    unsigned char pad40[4];
    void *list;
} Table;

typedef struct {
    unsigned char pad[3];
    unsigned char state;
} Proxy;

typedef struct {
    float x[4];
    float y[4];
    float z[4];
    float pos[4];
    unsigned char pad40[0x18];
    Proxy *proxy;
} Item;

extern unsigned char D_002E5C99;
extern float D_001D9448[];
extern unsigned char D_001DE3F8[];
extern void func_1864D0(Table *table);
extern void func_184728(char *item);
extern void func_0FB950(float *extent, const float *dims,
                        const float *x, const float *y, const float *z);
extern void func_085E58(void *pool, Proxy *proxy, float *lo, float *hi, unsigned int flags);

void func_185D08(Table *table, Item *item)
{
    float lo[4];
    float hi[4];
    float extent[4];
    float center[4];
    unsigned int i;
    Proxy *proxy;

    if (!D_002E5C99)
        return;

    for (i = 0; i < 2; ++i)
        table->ids[i] = -1;
    func_1864D0(table);
    func_184728((char *)item);
    func_0FB950(extent, D_001D9448, item->x, item->y, item->z);
    center[2] = item->pos[2] + item->y[2] * -0.5f;
    center[0] = item->pos[0] + item->y[0] * -0.5f;
    center[1] = item->pos[1] + item->y[1] * -0.5f;
    proxy = item->proxy;
    hi[0] = center[0] + extent[0];
    hi[1] = center[1] + extent[1];
    hi[2] = center[2] + extent[2];
    lo[0] = center[0] - extent[0];
    lo[1] = center[1] - extent[1];
    lo[2] = center[2] - extent[2];
    proxy->state = 0;
    func_085E58(D_001DE3F8, proxy, lo, hi, 0x181);
}
