/* USA LEVEL_01.REL:0x0A0AC0, FlushTexTransform, 184-byte body.
 * Pinned GNU EE -O2 -G0 links 180 bytes at each of the 20 reviewed
 * placements with their observed local bindings. The first difference
 * is the branch displacement at +0x14. The only independent difference
 * is the quadword clear at +0x60: the compiler stores zero directly.
 * Reopen with a qualified register-backed quadword zero lowering and
 * accepted controls for the local data and call bindings.
 * The byte flag gates the flush when nonzero and is set back to one.
 */
typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    unsigned int words[4];
} DLIB_GIFTAG;

extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag[];
extern float D_001F6710[];
extern unsigned char D_001F6720;

extern void SYSTEM_UpdateMatricies__Fv(void) __asm__("func_0A1C30");

void func_0A0AC0(void)
{
    int *list;
    int cursor;

    if (D_001F6720 != 0) {
        list = *(int **)(db_dlist + 0x54);
        *(DLIB_GIFTAG *)list[2] = g_cntTag[0];
        *(Quadword *)list[1] = 0;
        *(unsigned int *)(list[1] + 0xC) = 0x6C010014;
        *(Quadword *)(list[1] + 0x10) = *(const Quadword *)D_001F6710;
        *(unsigned short *)list[2] = 2;
        cursor = list[1];
        list[2] = cursor + 0x20;
        list[1] = cursor + 0x30;
        SYSTEM_UpdateMatricies__Fv();
        D_001F6720 = 1;
    }
}
