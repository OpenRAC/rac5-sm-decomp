/* USA FRONTEND:0x01FDD0. Looks up a name with alternate ID remaps and a fallback.
   The representative code and 40-byte switch table link exactly in isolation.
   Revisit when the other 20 sites can resolve the lookup and three data roles. */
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
