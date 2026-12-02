/* USA LEVEL_01:0x131F48. Selects a name key from one of two ID tables.
   The representative code and 40-byte switch table link exactly in isolation.
   Review the pointer return contract and per-module helper and data bindings before reuse. */
extern char *func_1324B0(int key);
extern int D_206F88[];
extern int D_206FB8[];

char *func_131F48(unsigned int id, int alternate)
{
    int key;

    if (id == 0)
        return 0;
    if (id == 24)
        id = 11;

    if (alternate) {
        switch (id) {
        case 15:
            id = 4;
            break;
        case 21:
            id = 7;
            break;
        case 22:
            id = 3;
            break;
        case 23:
            return func_1324B0(204);
        case 24:
            return func_1324B0(209);
        }
    }

    if (id >= 12)
        return 0;
    if (!alternate)
        key = D_206F88[id];
    else
        key = D_206FB8[id];
    return func_1324B0(key);
}
