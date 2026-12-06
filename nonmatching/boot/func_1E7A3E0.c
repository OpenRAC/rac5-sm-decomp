/* USA boot. The pinned link reproduces all 180 bytes. Keep this
   candidate pending a shared implementation with the level sorter,
   whose table and scratch array capacities differ. */
/* Sort the 32 particle group keys and publish their original indices. */
struct g7_entry {
    int key;
    char rest[0x24];
};

struct g7_state {
    char pad0[0x3C];
    struct g7_entry entries[32];
    unsigned int count;
    unsigned short idx[64];
    char pad1[9];
    unsigned char flag;
};

extern struct g7_state D_01F695A8;
extern void qsort(void *base, unsigned int n, unsigned int size,
                  int (*cmp)(const void *, const void *));
extern int par_compare_group_keys_01E7A3A0(const void *a, const void *b);

void func_1E7A3E0(void)
{
    int buf[64];
    unsigned int i;
    unsigned int j;
    unsigned int n1;
    unsigned int n2;

    n1 = D_01F695A8.count;
    for (i = 0; i != n1; i++) {
        buf[i * 2] = D_01F695A8.entries[i].key;
        buf[i * 2 + 1] = (int)i;
    }
    qsort(buf, D_01F695A8.count, 8, par_compare_group_keys_01E7A3A0);
    n2 = D_01F695A8.count;
    for (j = 0; j != n2; j++)
        D_01F695A8.idx[j] = (unsigned short)buf[j * 2 + 1];
    D_01F695A8.flag = 0;
}
