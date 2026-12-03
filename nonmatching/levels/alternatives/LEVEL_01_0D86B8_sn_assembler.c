/* USA LEVEL_01.REL:0x0D86B8, retained 204-byte C attempt with its switch table (3 December 2026); no matching credit.
 * With the per-source Ps2EeAs route all 204 body bytes and the 32-byte table match retail, and
 * the following alignment word is zero as in retail, but the assembler pads the section to
 * 208 bytes while the function symbol stays 204, which the level switch-table check rejects.
 * The pinned GNU assembler gives 204 bytes with one differing branch target (a hazard nop
 * placed before a join label instead of after it).
 * Reopen when the switch-table check accepts a padded section, or with a source the pinned
 * assembler reproduces.
 */
extern int func_0D85B8(void *m);

typedef struct {
    char pad0[4];
    int f4;
    char pad8[4];
    int f0C;
    int f10;
    char pad14[8];
    float f1C;
    float f20;
    float f24;
    char pad28[0x4C - 0x28];
    int f4C;
} Thing;

int func_0D86B8(Thing *m)
{
    if (m->f4 == 0) {
        m->f4C = -2;
    }

    switch (m->f4C) {
    case -2:
    case -1:
    case 0:
        break;
    case 1:
        func_0D85B8(m);
        break;
    case 3:
        m->f24 = m->f24 + m->f1C;
        if (m->f20 < m->f24) {
            m->f4C = 1;
            m->f0C = m->f10;
            m->f24 = 0.0f;
        }
        break;
    case 2:
        m->f24 = m->f24 - m->f1C;
        if (m->f24 < -m->f20) {
            m->f4C = 1;
            m->f0C = m->f10;
            m->f24 = 0.0f;
        }
        break;
    }

    return m->f4C != 0;
}
