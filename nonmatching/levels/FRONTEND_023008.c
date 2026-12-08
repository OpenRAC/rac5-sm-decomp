/*
 * USA FRONTEND.REL:0x023008, 84 bytes. A targeted local link reproduced
 * 84/84 body bytes with sdk991111 and the GNU EE assembler at -O2 -G0.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
/* FRONTEND:0x023008 -- walks the list of global destructors and calls each one. Ported from rac-sac-decomp src/levels/shared/__do_global_dtors.c (__do_global_dtors). */
typedef void (*dtor_entry)(void);

extern char *D_001054FC;

void func_023008(void)
{
    while (*(dtor_entry *)D_001054FC) {
        D_001054FC = D_001054FC + 4;
        ((dtor_entry)*(dtor_entry *)(D_001054FC - 4))();
    }
}
