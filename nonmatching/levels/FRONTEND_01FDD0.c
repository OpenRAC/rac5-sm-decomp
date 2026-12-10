/*
 * USA FRONTEND.REL:0x01FDD0, 188 bytes. A targeted local link reproduced
 * 188/188 body bytes and the 40-byte jump table at 0x109B70 with pinned and
 * the GNU EE assembler at -O2 -G0.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
extern char *func_01F778(int key);
extern char D_0326F8[];
extern char *D_03274C;
extern int D_032750[];

char *func_01FDD0(int id, int alternate)
{
    char *name;

    if (id == 0)
        return D_03274C;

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
            return func_01F778(196);
        case 24:
            return func_01F778(197);
        }
    }

    if ((unsigned int)id >= 12)
        return D_03274C;
    name = func_01F778(D_032750[id]);
    if (name == D_0326F8)
        return D_03274C;
    return name;
}
