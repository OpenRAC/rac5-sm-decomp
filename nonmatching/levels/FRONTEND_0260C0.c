/*
 * USA FRONTEND.REL:0x0260C0, 920 bytes. A targeted local link reproduced
 * 920/920 body bytes and the 188-byte jump table at 0x10A070 with sdk991111
 * and the GNU EE assembler at -O2 -G0.
 * The focused replay reproduced all 21 USA modules with unpinned tools. No
 * matching credit. Reopen for pinned qualification and review of applicable
 * placements.
 */
/* FRONTEND:0x0260C0, 920 bytes. Interpret one DWARF frame instruction. */
struct cie_info {
    char *augmentation;
    void *eh_ptr;
    int code_align;
    int data_align;
    unsigned int ra_column;
};

struct frame_state {
    void *cfa;
    void *eh_ptr;
    long cfa_offset;
    long args_size;
    long reg_or_offset[80];
    unsigned short cfa_reg;
    unsigned short retaddr_column;
    char saved[80];
};

struct frame_state_internal {
    struct frame_state s;
    struct frame_state_internal *saved_state;
};

struct unaligned_word {
    unsigned int value;
} __attribute__((packed));

struct unaligned_halfword {
    unsigned short value;
} __attribute__((packed));

typedef char frame_state_size_check[sizeof(struct frame_state) == 0x2f0 ? 1 : -1];
typedef char frame_state_internal_size_check[sizeof(struct frame_state_internal) == 0x2f8 ? 1 : -1];

extern unsigned int func_0258C0(unsigned char *, unsigned int *);
extern void *malloc(unsigned int);
extern void free(void *);
extern void abort(void);

void *func_0260C0(void *p, struct frame_state_internal *state, struct cie_info *info, void **pcp)
{
    unsigned int insn = *(unsigned char *)p++;
    unsigned int reg, reg2;
    int offset;

    if (insn & 0x40) {
        *pcp += (insn & 0x3f) * info->code_align;
    } else if (insn & 0x80) {
        reg = insn & 0x3f;
        p = (void *)func_0258C0(p, (unsigned int *)&offset);
        offset *= info->data_align;
        state->s.saved[reg] = 1;
        state->s.reg_or_offset[reg] = (int)offset;
    } else if (insn & 0xc0) {
        reg = insn & 0x3f;
        state->s.saved[reg] = 0;
    } else switch (insn) {
    case 0:
        break;
    case 1:
        *pcp = (void *)((struct unaligned_word *)p)->value;
        p += 4;
        break;
    case 2:
        *pcp += *(unsigned char *)p;
        p += 1;
        break;
    case 3:
        *pcp += ((struct unaligned_halfword *)p)->value;
        p += 2;
        break;
    case 4:
        *pcp += ((struct unaligned_word *)p)->value;
        p += 4;
        break;
    case 5:
        p = (void *)func_0258C0(p, &reg);
        p = (void *)func_0258C0(p, (unsigned int *)&offset);
        offset *= info->data_align;
        state->s.saved[reg] = 1;
        state->s.reg_or_offset[reg] = (int)offset;
        break;
    case 6:
        p = (void *)func_0258C0(p, &reg);
        state->s.saved[reg] = 0;
        break;
    case 7:
    case 8:
        break;
    case 9:
        p = (void *)func_0258C0(p, &reg);
        p = (void *)func_0258C0(p, &reg2);
        state->s.saved[reg] = 2;
        state->s.reg_or_offset[reg] = reg2;
        break;
    case 12:
        p = (void *)func_0258C0(p, &reg);
        p = (void *)func_0258C0(p, (unsigned int *)&offset);
        state->s.cfa_reg = reg;
        state->s.cfa_offset = (int)offset;
        break;
    case 13:
        p = (void *)func_0258C0(p, &reg);
        state->s.cfa_reg = reg;
        break;
    case 14:
        p = (void *)func_0258C0(p, (unsigned int *)&offset);
        state->s.cfa_offset = (int)offset;
        break;
    case 10: {
        struct frame_state_internal *s = malloc(sizeof(*s));
        *s = *state;
        state->saved_state = s;
        break;
    }
    case 11: {
        struct frame_state_internal *s = state->saved_state;
        *state = *s;
        free(s);
        break;
    }
    case 0x2d:
        for (reg = 16; reg < 32; reg++) {
            state->s.saved[reg] = 1;
            state->s.reg_or_offset[reg] = (reg - 16) * 4;
        }
        break;
    case 0x2e:
        p = (void *)func_0258C0(p, (unsigned int *)&offset);
        state->s.args_size = (int)offset;
        break;
    default:
        abort();
    }
    return p;
}
