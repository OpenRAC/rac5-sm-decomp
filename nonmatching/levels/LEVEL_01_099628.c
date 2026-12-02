/* USA LEVEL_01.REL:0x099628, 484 bytes. Draw-entry finalization, qsort of 20-byte entries, and partition/flag updates for the selected frame.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 424 linked bytes,
 * 117 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Recover the original separation of the count field, list entry base, and frame-relative partition pointer across qsort.
 */

struct DrawEntry {
    unsigned int key;
    unsigned char unknown[16];
};

struct DrawList {
    char unknown[0x28];
    struct DrawEntry *entries;
    int count;
    char unknown30[4];
    short class_start[33];
    char unknown76[0x1704 - 0x76];
    unsigned char needs_setup;
    unsigned char has_mode;
    char unknown1706[6];
};

extern struct DrawList D_0029AEF8[];
extern struct DrawEntry *D_0029C618[];
extern int D_00210A38[][2];
extern void func_099540(int);
extern int func_0993F8(const void *, const void *);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));

void func_099628(int frame)
{
    struct DrawList *list;
    int entry = 0;
    int render_class = 0;
    int needs_setup = 0;
    int has_mode = 0;

    func_099540(frame);
    list = &D_0029AEF8[frame];
    list->count = D_0029C618[frame] - list->entries + 1;
    qsort(list->entries, list->count, sizeof(*list->entries), func_0993F8);

    while (entry < list->count) {
        unsigned int key = list->entries[entry].key;
        int cls = key >> 27;
        if ((unsigned int)(cls - 20) < 4) {
            int mode = (key >> 10) & 3;
            if (mode != 2) {
                int *state = D_00210A38[(key >> 6) & 15];
                needs_setup |= ((unsigned int)state[0] - 1 >= 2)
                             | ((unsigned int)state[1] >= 2);
            }
            has_mode |= mode;
        }
        while (render_class <= cls)
            list->class_start[render_class++] = entry;
        ++entry;
    }

    list->has_mode = has_mode != 0;
    list->needs_setup = needs_setup != 0;
    while (render_class < 33)
        list->class_start[render_class++] = entry;
}
