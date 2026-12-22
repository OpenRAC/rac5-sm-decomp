/* RAC5 role
 * Symbol: func_01E98E48
 * Name: ReadCommonFrameInfo
 * Kind: descriptive
 * Subsystem: Runtime / Stack unwinding
 * Confidence: high
 * Behavior: Reads the common information record that belongs to a frame entry:
 *   its augmentation string, exception table pointer, code and data alignment
 *   and return column. Returns the address of the first unwind instruction, or
 *   null for an unknown augmentation.
 * Evidence: __frame_state_for calls this body. The accepted decoders
 *   func_0258C0 and func_025908 read the variable-length numbers. A string
 *   that starts with z also carries a length to skip.
 * Scope: SCUS_976.15, BOOT 0x01E98E48, one placement
 */

/* USA boot 0x01E98E48, 260 bytes. Adapted from the accepted
 * src/levels/frontend/FRONTEND_025FB8.c, itself ported from
 * OpenRAC/rac2-decomp src/core/00123C28-rc2.c.
 */
/* SPDX-License-Identifier: MIT
 * MIT License
 *
 * Copyright (c) 2026 RC2 decomp contributions
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;

extern int strcmp(const char *, const char *);
extern unsigned int strlen(const char *);
extern unsigned char *func_0258C0(s32, s32);
extern unsigned char *func_025908(s32, s32);
extern const char D_01F20840[];
extern const char D_01F20848[];

struct BootCieInfo {
    const char *augmentation;
    void *exception_table;
    int code_alignment;
    int data_alignment;
    unsigned int return_column;
};

typedef struct {
    s32 value;
} __attribute__((packed)) Unaligned32;

const unsigned char *func_01E98E48(const unsigned char *entry,
                                   struct BootCieInfo *info)
{
    unsigned int length;
    const unsigned char *cie;
    const unsigned char *augmentation_end;
    const unsigned char *read_ptr;

    cie = entry - *(const s32 *)(entry + 4) + 0xD;
    info->augmentation = (const char *)cie;
    if (strcmp(info->augmentation, D_01F20840) != 0 &&
        strcmp(info->augmentation, D_01F20848) != 0 &&
        *info->augmentation != 'z')
        return 0;

    augmentation_end = (const unsigned char *)info->augmentation +
                       strlen(info->augmentation);
    read_ptr = augmentation_end + 1;
    if (strcmp(info->augmentation, D_01F20848) == 0) {
        info->exception_table = (void *)((Unaligned32 *)read_ptr)->value;
        read_ptr = augmentation_end + 5;
    } else {
        info->exception_table = 0;
    }

    read_ptr = func_025908((s32)func_0258C0((s32)read_ptr,
                                          (s32)&info->code_alignment),
                           (s32)&info->data_alignment);
    info->return_column = *read_ptr++;
    if (*info->augmentation == 'z') {
        read_ptr = func_0258C0((s32)read_ptr, (s32)&length);
        read_ptr += length;
    }
    return read_ptr;
}
