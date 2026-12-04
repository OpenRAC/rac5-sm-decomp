/* USA LEVEL_01.REL:0x110090. Measured with pinned.
 * Linked 1100 of 1280 bytes with 310 differing words.
 * First difference at +0x0.
 * Reopen after recovering the global base loads and scratch lifetimes in the six relocation loops.
 */
struct BogHeader {
    char tag[4];
    unsigned int version, header_size, unknown_0c, flags;
    unsigned int offset_14, count_18, offset_1c, count_20;
    unsigned int offset_24, count_28, offset_2c, count_30, offset_34, count_38;
    unsigned int offset_3c, count_40, offset_44, count_48, offset_4c, count_50;
    unsigned int offset_54, count_58, offset_5c, count_60;
    unsigned int offset_64, count_68, offset_6c, count_70;
};

struct BogRecord18 {
    unsigned int unknown[4], payload, unknown_14;
};

struct BogRecord44 {
    unsigned int unknown_00, data_04, data_08, data_0c;
    unsigned int unknown_10[13];
};

struct BogRecord80 {
    unsigned int unknown_00[16], data_40, unknown_44[4], data_54;
    unsigned int unknown_58[10];
};

struct BogRecord10 {
    unsigned int unknown[3], data_0c;
};

struct BogLastRecord18 {
    unsigned int unknown_00, data_04, data_08, unknown_0c[3];
};

struct BogTables {
    unsigned int flags;
    char *table_04;
    unsigned int count_08;
    char *table_0c;
    unsigned int count_10;
    struct BogRecord18 *table_14;
    unsigned int count_18;
    char *table_1c;
    unsigned int count_20;
    struct BogRecord18 *table_24;
    unsigned int count_28;
    char *table_2c;
    unsigned int count_30;
    struct BogRecord44 *table_34;
    unsigned int count_38;
    char *table_3c;
    unsigned int count_40;
    struct BogRecord80 *table_44;
    unsigned int count_48;
    char *table_4c;
    unsigned int count_50;
    struct BogRecord10 *table_54;
    unsigned int count_58;
    struct BogLastRecord18 *table_5c;
    unsigned int count_60;
    unsigned int unknown_64[3];
};

extern struct BogTables *D_00206D90;
extern char *D_00206D94;
extern char D_002175F8[];
extern char D_00217600[];
extern void *func_10F7A0(int size, int type, char *file, int line);
extern int memcmp(const void *left, const void *right, unsigned int length);
extern void free(void *ptr);
extern void *memset(void *ptr, int value, unsigned int length);

int func_110090(void *data, int unused_1, int unused_2)
{
    const struct BogHeader *header = data;
    unsigned int i;

    if (memcmp(header->tag, D_002175F8, 4) != 0 || header->version != 0x3c)
        return 0;
    if (header->header_size < 0x75)
        return 1;

    D_00206D94 = data;
    if (D_00206D90 != 0)
        free(D_00206D90);
    D_00206D90 = func_10F7A0(sizeof(*D_00206D90), 0xf, D_00217600, 100);
    if (D_00206D90 == 0)
        return 0;
    memset(D_00206D90, 0, sizeof(*D_00206D90));

    D_00206D90->flags = header->flags | 0xff000000u;
    D_00206D90->count_08 = header->count_18;
    if (header->count_18 != 0)
        D_00206D90->table_04 = D_00206D94 + header->offset_14;
    D_00206D90->count_10 = header->count_20;
    if (header->count_20 != 0)
        D_00206D90->table_0c = D_00206D94 + header->offset_1c;

    D_00206D90->count_18 = header->count_68;
    D_00206D90->count_20 = header->count_70;
    if (header->count_68 != 0) {
        D_00206D90->table_14 = (struct BogRecord18 *)(D_00206D94 + header->offset_64);
        D_00206D90->table_1c = D_00206D94 + header->offset_6c;
        if (D_00206D90->count_18 != 0) {
            i = 0;
            do {
                struct BogRecord18 *record = &D_00206D90->table_14[i];
                if (record->payload != 0)
                    record->payload += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_18);
        }
    }

    if (header->count_58 != 0) {
        D_00206D90->table_24 = (struct BogRecord18 *)(D_00206D94 + header->offset_54);
        D_00206D90->table_2c = D_00206D94 + header->offset_5c;
        D_00206D90->count_28 = header->count_58;
        D_00206D90->count_30 = header->count_60;
        if (D_00206D90->count_28 != 0) {
            i = 0;
            do {
                struct BogRecord18 *record = &D_00206D90->table_24[i];
                if (record->payload != 0)
                    record->payload += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_28);
        }
    }

    D_00206D90->count_40 = header->count_28;
    D_00206D90->count_38 = header->count_30;
    D_00206D90->count_48 = header->count_38;
    if (header->count_38 != 0) {
        D_00206D90->table_3c = header->count_28 != 0 ? D_00206D94 + header->offset_24 : 0;
        D_00206D90->table_34 = (struct BogRecord44 *)(D_00206D94 + header->offset_2c);
        D_00206D90->table_44 = (struct BogRecord80 *)(D_00206D94 + header->offset_34);
        if (D_00206D90->count_38 != 0) {
            i = 0;
            do {
                struct BogRecord44 *record = &D_00206D90->table_34[i];
                if (record->data_04 != 0)
                    record->data_04 += (unsigned int)D_00206D94;
                if (record->data_08 != 0)
                    record->data_08 += (unsigned int)D_00206D94;
                if (record->data_0c != 0)
                    record->data_0c += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_38);
        }
        if (D_00206D90->count_48 != 0) {
            i = 0;
            do {
                struct BogRecord80 *record = &D_00206D90->table_44[i];
                record->data_40 += (unsigned int)D_00206D94;
                if (record->data_54 != 0)
                    record->data_54 += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_48);
        }
    }

    D_00206D90->count_50 = header->count_40;
    if (header->count_40 != 0)
        D_00206D90->table_4c = D_00206D94 + header->offset_3c;
    D_00206D90->count_58 = header->count_48;
    D_00206D90->count_60 = header->count_50;
    if (header->count_50 != 0) {
        D_00206D90->table_54 = (struct BogRecord10 *)(D_00206D94 + header->offset_44);
        D_00206D90->table_5c = (struct BogLastRecord18 *)(D_00206D94 + header->offset_4c);
        if (D_00206D90->count_58 != 0) {
            i = 0;
            do {
                struct BogRecord10 *record = &D_00206D90->table_54[i];
                if (record->data_0c != 0)
                    record->data_0c += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_58);
        }
        if (D_00206D90->count_60 != 0) {
            i = 0;
            do {
                struct BogLastRecord18 *record = &D_00206D90->table_5c[i];
                record->data_04 += (unsigned int)D_00206D94;
                if (record->data_08 != 0)
                    record->data_08 += (unsigned int)D_00206D94;
                ++i;
            } while (i < D_00206D90->count_60);
        }
    }
    return 1;
}
