/* RAC5 role
 * Symbol: func_01E98F50
 * Name: execute_cfa_insn
 * Kind: descriptive
 * Subsystem: C++ runtime / Exceptions
 * Confidence: high
 * Behavior: Carries out one instruction of a frame description and returns
 *   the address after it. It moves the code position, records where a register
 *   was saved, sets the frame address register and offset, or saves and
 *   restores the whole state. An unknown instruction stops the program.
 * Evidence: __frame_state_for calls it for the common part and for the part
 *   of one function. func_0258C0 reads the packed numbers, and malloc and free
 *   hold the saved states. The body is that of execute_cfa_insn in the public
 *   GCC runtime.
 * Scope: SCUS_976.15, BOOT 0x01E98F50, one placement
 */

/* USA boot 0x01E98F50, 920 bytes. It follows execute_cfa_insn in gcc/frame.c
 * of GCC 2.95.3 (public gcc-mirror commit
 * 7f236610e99c7a11fb18f056b6446b3c7c40979c), GPL-2.0-or-later with the libgcc
 * linking exception.
 */
/* Subroutines needed for unwinding stack frames for exception handling.  */
/* Compile this one with gcc.  */
/* Copyright (C) 1997, 1998, 2000 Free Software Foundation, Inc.
   Contributed by Jason Merrill <jason@cygnus.com>.

This file is part of GNU CC.

GNU CC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2, or (at your option)
any later version.

GNU CC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with GNU CC; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */
/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */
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

void *func_01E98F50(void *p, struct frame_state_internal *state, struct cie_info *info, void **pcp)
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
