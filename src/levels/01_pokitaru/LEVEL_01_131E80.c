/* LEVEL_01:0x131E80. Resolves an entry through the default table or special type cases. */
typedef struct Entry Entry;
extern Entry *D_00206F54;
extern int D_00206F58[];
extern Entry D_00206FF0;
extern Entry *func_1324B0(int, int);

Entry *func_131E80(unsigned int type, int special)
{
    Entry *result;

    if (type != 0) {
        if (special != 0) {
            switch (type) {
            case 15: type = 4; break;
            case 21: type = 7; break;
            case 22: type = 3; break;
            case 23: return func_1324B0(0xc4, special);
            case 24: return func_1324B0(0xc5, special);
            }
        }
        if (type < 12) {
            result = func_1324B0(D_00206F58[type], special);
            if (result != &D_00206FF0) {
                return result;
            }
        }
    }
    return D_00206F54;
}
