/* RAC5 role
 * Symbol: radmemcpy
 * Name: radmemcpy
 * Kind: recovered
 * Subsystem: RAD library / Memory
 * Confidence: high
 * Behavior: Copies a memory area forward. Above 23 bytes it aligns the
 *   destination to 16 bytes and then copies quadwords, with three variants for
 *   a source that is equally aligned, on 8 bytes, or not aligned; long copies
 *   ask the data cache for data ahead.
 * Evidence: The boot symbol table names this address. BinkAudioDecompress
 *   and BinkDoFrame call it with destination, source and byte count.
 * Scope: SCUS_976.15, BOOT 0x01EAF900, one placement
 */

/* USA boot 0x01EAF900, 2120 bytes. */
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    unsigned long value;
} __attribute__((packed)) UnalignedLong;

typedef struct {
    unsigned int value;
} __attribute__((packed)) UnalignedWord;

/* Loads 64 bits. */
static __inline__ unsigned long ld_asm(const void *from)
{
    unsigned long result;

    /* FAKEMATCH: a plain load. The compiler mixes its own loads with the pcpyld operations behind them; retail keeps
     * the order of the source. */
    __asm__("ld %0, %1" : "=r"(result) : "m"(*(const unsigned long *)from));
    return result;
}

/* A quadword from two 64-bit registers. */
static __inline__ u128 pcpyld_asm(unsigned long high, unsigned long low)
{
    u128 result;

    /* FAKEMATCH: one multimedia operation on 64-bit registers. The builtin function of the compiler takes quadwords and
     * copies the registers first; retail has no copy. */
    __asm__("pcpyld %0, %1, %2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

/* Replaces the low 64 bits of a quadword. */
static __inline__ u128 ld_low_asm(u128 quad, const void *from)
{
    /* FAKEMATCH: a 64-bit load that keeps the upper half of the register. C has no operation on half a quadword. */
    __asm__("ld %0, %1" : "=r"(quad) : "m"(*(const unsigned long *)from), "0"(quad));
    return quad;
}

/* Loads a word from any address. */
static __inline__ unsigned int ulw_asm(const void *from)
{
    unsigned int result;

    /* FAKEMATCH: first half of an unaligned load. The compiler keeps the two halves of its own load together; retail
     * has another instruction between them. */
    __asm__("lwl %0, %1" : "=r"(result) : "m"(*(const unsigned int *)((const char *)from + 3)));
    /* FAKEMATCH: second half of the same load. */
    __asm__("lwr %0, %1" : "=r"(result) : "m"(*(const unsigned int *)from), "0"(result));
    return result;
}

/* Asks the data cache for an address. */
static __inline__ void pref_asm(const void *from)
{
    /* FAKEMATCH: one prefetch instruction. No compiler of the project has a form for it. */
    __asm__ __volatile__("pref 0, %0" : : "m"(*(const unsigned char *)from));
}

/* Loads 64 bits from any address. */
static __inline__ unsigned long uld_asm(const unsigned char *from, int offset)
{
    unsigned long result;

    /* FAKEMATCH: first half of an unaligned load. The compiler keeps the two halves of its own load together; retail
     * has the first halves of all loads in front of the second ones. */
    __asm__("ldl %0, %1" : "=r"(result) : "m"(*(const unsigned long *)(from + offset + 7)));
    /* FAKEMATCH: second half of the same load. */
    __asm__("ldr %0, %1" : "=r"(result) : "m"(*(const unsigned long *)(from + offset)), "0"(result));
    return result;
}

/* Stores one quadword. */
static __inline__ void sq_asm(void *to, u128 value)
{
    /* FAKEMATCH: a plain store. The compiler moves other operations between its own stores; retail keeps them
     * together. */
    __asm__("sq %1, %0" : "=m"(*(u128 *)to) : "r"(value));
}

void radmemcpy(void *destination, const void *source, unsigned int count)
{
    unsigned char *dst = destination;
    const unsigned char *src = source;
    const unsigned char *end;

    if (count < 24) {
        end = src + (count & ~7u);
        count &= 7;
        while (src != end) {
            ((UnalignedLong *)dst)->value = uld_asm(src, 0);
            src += 8;
            dst += 8;
        }
        if (count & 4) {
            count -= 4;
            ((UnalignedWord *)dst)->value = ulw_asm(src);
            /* FAKEMATCH: the group keeps these two steps here, as in retail; without it the compiler joins the first
             * one with the same step at the end of the function. */
            do {
                dst += 4;
                src += 4;
            } while (0);
        }
        goto last_bytes;
    }
    if (((unsigned int)dst & 15) == 0) {
        if (((unsigned int)src & 15) == 0)
            goto source_16;
        if (((unsigned int)src & 7) == 0)
            goto source_8;
        goto source_1;
    }
    end = (const unsigned char *)((unsigned int)dst & 3);
    if (end != 0) {
        end = (const unsigned char *)(4 - (unsigned int)end);
        count -= (unsigned int)end;
        end = (unsigned int)end + src;
        do {
            *dst++ = *src++;
        } while (src != end);
    }
    if ((unsigned int)dst & 4) {
        *(unsigned int *)dst = ulw_asm(src);
        count -= 4;
        src += 4;
        dst += 4;
    }
    if (((unsigned int)dst & 15) == ((unsigned int)src & 15)) {
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = *(const unsigned long *)src;
            count -= 8;
            src += 8;
            dst += 8;
        }
    source_16:
        if (count >= 0x1200) {
            end = src + (count & ~127u);
            count &= 127;
            /* FAKEMATCH: two empty instructions; they put the start of the loop on a multiple of sixteen. The compiler
             * aligns a loop to eight only. */
            __asm__ __volatile__("nop\n\tnop");
            do {
                u128 q0, q1, q2, q3, q4, q5, q6, q7;

                pref_asm(src + 0xC0);
                q0 = *(const u128 *)src;
                q1 = ((const u128 *)src)[1];
                q2 = ((const u128 *)src)[2];
                q3 = ((const u128 *)src)[3];
                q4 = ((const u128 *)src)[4];
                q5 = ((const u128 *)src)[5];
                q6 = ((const u128 *)src)[6];
                q7 = ((const u128 *)src)[7];
                sq_asm(dst, q0);
                sq_asm((u128 *)dst + 1, q1);
                sq_asm((u128 *)dst + 2, q2);
                sq_asm((u128 *)dst + 3, q3);
                sq_asm((u128 *)dst + 4, q4);
                sq_asm((u128 *)dst + 5, q5);
                sq_asm((u128 *)dst + 6, q6);
                sq_asm((u128 *)dst + 7, q7);
                src += 128;
                dst += 128;
            } while (src != end);
        }
        end = src + (count & ~63u);
        count &= 63;
        while (src != end) {
            u128 q0, q1, q2, q3;

            q0 = *(const u128 *)src;
            q1 = ((const u128 *)src)[1];
            q2 = ((const u128 *)src)[2];
            q3 = ((const u128 *)src)[3];
            sq_asm(dst, q0);
            sq_asm((u128 *)dst + 1, q1);
            sq_asm((u128 *)dst + 2, q2);
            sq_asm((u128 *)dst + 3, q3);
            src += 64;
            dst += 64;
        }
        if (count & 32) {
            u128 q0, q1;

            /* FAKEMATCH: the group keeps the count behind the copy, as in retail; without it the compiler moves the
             * count between the two loads. */
            do {
                q0 = *(const u128 *)src;
                q1 = ((const u128 *)src)[1];
                sq_asm(dst, q0);
                sq_asm((u128 *)dst + 1, q1);
            } while (0);
            count -= 32;
            dst += 32;
            src += 32;
        }
        if (count & 16) {
            u128 q0;

            count -= 16;
            q0 = *(const u128 *)src;
            sq_asm(dst, q0);
            src += 16;
            dst += 16;
        }
    } else {
        if ((unsigned int)src & 7)
            goto unaligned;
        if ((unsigned int)dst & 8) {
            *(unsigned long *)dst = *(const unsigned long *)src;
            count -= 8;
            src += 8;
            dst += 8;
        }
    source_8:
        if (count >= 0x1200) {
            end = src + (count & ~127u);
            count &= 127;
            do {
                unsigned long h0, h1, h2, h3, h4, h5, h6, h7;
                u128 q0, q1, q2, q3, q4, q5, q6, q7;

                pref_asm(src + 0xC0);
                h0 = ld_asm(src + 8);
                h1 = ld_asm(src + 24);
                h2 = ld_asm(src + 40);
                h3 = ld_asm(src + 56);
                h4 = ld_asm(src + 72);
                h5 = ld_asm(src + 88);
                h6 = ld_asm(src + 104);
                h7 = ld_asm(src + 120);
                q0 = pcpyld_asm(h0, h0);
                q1 = pcpyld_asm(h1, h1);
                q2 = pcpyld_asm(h2, h2);
                q3 = pcpyld_asm(h3, h3);
                q4 = pcpyld_asm(h4, h4);
                q5 = pcpyld_asm(h5, h5);
                q6 = pcpyld_asm(h6, h6);
                q7 = pcpyld_asm(h7, h7);
                q0 = ld_low_asm(q0, src);
                q1 = ld_low_asm(q1, src + 16);
                q2 = ld_low_asm(q2, src + 32);
                q3 = ld_low_asm(q3, src + 48);
                q4 = ld_low_asm(q4, src + 64);
                q5 = ld_low_asm(q5, src + 80);
                q6 = ld_low_asm(q6, src + 96);
                q7 = ld_low_asm(q7, src + 112);
                sq_asm(dst, q0);
                sq_asm((u128 *)dst + 1, q1);
                sq_asm((u128 *)dst + 2, q2);
                sq_asm((u128 *)dst + 3, q3);
                sq_asm((u128 *)dst + 4, q4);
                sq_asm((u128 *)dst + 5, q5);
                sq_asm((u128 *)dst + 6, q6);
                sq_asm((u128 *)dst + 7, q7);
                src += 128;
                dst += 128;
            } while (src != end);
        }
        end = src + (count & ~63u);
        count &= 63;
        while (src != end) {
            unsigned long h0, h1, h2, h3;
            u128 q0, q1, q2, q3;

            h0 = ld_asm(src + 8);
            h1 = ld_asm(src + 24);
            h2 = ld_asm(src + 40);
            h3 = ld_asm(src + 56);
            q0 = pcpyld_asm(h0, h0);
            q1 = pcpyld_asm(h1, h1);
            q2 = pcpyld_asm(h2, h2);
            q3 = pcpyld_asm(h3, h3);
            q0 = ld_low_asm(q0, src);
            q1 = ld_low_asm(q1, src + 16);
            q2 = ld_low_asm(q2, src + 32);
            q3 = ld_low_asm(q3, src + 48);
            sq_asm(dst, q0);
            sq_asm((u128 *)dst + 1, q1);
            sq_asm((u128 *)dst + 2, q2);
            sq_asm((u128 *)dst + 3, q3);
            src += 64;
            dst += 64;
        }
        if (count & 32) {
            unsigned long h0, h1;
            u128 q0, q1;

            h0 = ld_asm(src + 8);
            h1 = ld_asm(src + 24);
            q0 = pcpyld_asm(h0, h0);
            q1 = pcpyld_asm(h1, h1);
            q0 = ld_low_asm(q0, src);
            q1 = ld_low_asm(q1, src + 16);
            sq_asm(dst, q0);
            sq_asm((u128 *)dst + 1, q1);
            count -= 32;
            dst += 32;
            src += 32;
        }
        if (count & 16) {
            unsigned long h0;
            u128 q0;

            count -= 16;
            h0 = ld_asm(src + 8);
            q0 = pcpyld_asm(h0, h0);
            q0 = ld_low_asm(q0, src);
            *(u128 *)dst = q0;
            src += 16;
            dst += 16;
        }
    }
    if (count < 8)
        goto below_8;
    if (count == 8)
        goto copy_8;
    if (count < 13)
        goto below_13;
    if (count >= 15)
        goto copy_15;
    if (count == 14)
        goto copy_14;
    goto copy_13;
below_13:
    if (count < 11)
        goto below_11;
    if (count >= 12)
        goto copy_12;
    goto copy_11;
below_11:
    if (count == 10)
        goto copy_10;
    goto copy_9;
below_8:
    if (count == 0)
        return;
    if (count < 5)
        goto below_5;
    if (count >= 7)
        goto copy_7;
    if (count == 6)
        goto copy_6;
    goto copy_5;
below_5:
    if (count < 3)
        goto below_3;
    if (count >= 4)
        goto copy_4;
    goto copy_3;
below_3:
    if (count == 2)
        goto copy_2;
copy_1:
    *(unsigned char *)dst = *(const unsigned char *)src;
    return;
copy_2:
    *(unsigned short *)dst = *(const unsigned short *)src;
    return;
copy_3:
    *(unsigned short *)dst = *(const unsigned short *)src;
    *(unsigned char *)(dst + 2) = *(const unsigned char *)(src + 2);
    return;
copy_4:
    *(unsigned int *)dst = *(const unsigned int *)src;
    return;
copy_5:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned char *)(dst + 4) = *(const unsigned char *)(src + 4);
    return;
copy_6:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned short *)(dst + 4) = *(const unsigned short *)(src + 4);
    return;
copy_7:
    *(unsigned int *)dst = *(const unsigned int *)src;
    *(unsigned short *)(dst + 4) = *(const unsigned short *)(src + 4);
    *(unsigned char *)(dst + 6) = *(const unsigned char *)(src + 6);
    return;
copy_8:
    *(unsigned long *)dst = *(const unsigned long *)src;
    return;
copy_9:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned char *)(dst + 8) = *(const unsigned char *)(src + 8);
    return;
copy_10:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned short *)(dst + 8) = *(const unsigned short *)(src + 8);
    return;
copy_11:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned short *)(dst + 8) = *(const unsigned short *)(src + 8);
    *(unsigned char *)(dst + 10) = *(const unsigned char *)(src + 10);
    return;
copy_12:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    return;
copy_13:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned char *)(dst + 12) = *(const unsigned char *)(src + 12);
    return;
copy_14:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned short *)(dst + 12) = *(const unsigned short *)(src + 12);
    return;
copy_15:
    *(unsigned long *)dst = *(const unsigned long *)src;
    *(unsigned int *)(dst + 8) = *(const unsigned int *)(src + 8);
    *(unsigned short *)(dst + 12) = *(const unsigned short *)(src + 12);
    *(unsigned char *)(dst + 14) = *(const unsigned char *)(src + 14);
    return;
unaligned:
    if ((unsigned int)dst & 8) {
        *(unsigned long *)dst = uld_asm(src, 0);
        count -= 8;
        src += 8;
        dst += 8;
    }
source_1:
    if (count >= 0x800) {
        end = src + (count & ~127u);
        count &= 127;
        /* FAKEMATCH: two empty instructions; they put the start of the loop on a multiple of sixteen. The compiler
         * aligns a loop to eight only. */
        __asm__ __volatile__("nop\n\tnop");
        do {
            unsigned long l0, h0, l1, h1, l2, h2, l3, h3, l4, h4, l5, h5, l6, h6, l7, h7;
            u128 q0, q1, q2, q3, q4, q5, q6, q7;

            pref_asm(src + 0xC0);
            l0 = uld_asm(src, 0);
            h0 = uld_asm(src, 8);
            l1 = uld_asm(src, 16);
            h1 = uld_asm(src, 24);
            l2 = uld_asm(src, 32);
            h2 = uld_asm(src, 40);
            l3 = uld_asm(src, 48);
            h3 = uld_asm(src, 56);
            l4 = uld_asm(src, 64);
            h4 = uld_asm(src, 72);
            l5 = uld_asm(src, 80);
            h5 = uld_asm(src, 88);
            l6 = uld_asm(src, 96);
            h6 = uld_asm(src, 104);
            l7 = uld_asm(src, 112);
            h7 = uld_asm(src, 120);
            q0 = pcpyld_asm(h0, l0);
            q1 = pcpyld_asm(h1, l1);
            q2 = pcpyld_asm(h2, l2);
            q3 = pcpyld_asm(h3, l3);
            q4 = pcpyld_asm(h4, l4);
            q5 = pcpyld_asm(h5, l5);
            q6 = pcpyld_asm(h6, l6);
            q7 = pcpyld_asm(h7, l7);
            sq_asm(dst, q0);
            sq_asm((u128 *)dst + 1, q1);
            sq_asm((u128 *)dst + 2, q2);
            sq_asm((u128 *)dst + 3, q3);
            sq_asm((u128 *)dst + 4, q4);
            sq_asm((u128 *)dst + 5, q5);
            sq_asm((u128 *)dst + 6, q6);
            sq_asm((u128 *)dst + 7, q7);
            src += 128;
            dst += 128;
        } while (src != end);
    }
    end = src + (count & ~63u);
    count &= 63;
    while (src != end) {
        unsigned long l0, h0, l1, h1, l2, h2, l3, h3;
        u128 q0, q1, q2, q3;

        l0 = uld_asm(src, 0);
        h0 = uld_asm(src, 8);
        l1 = uld_asm(src, 16);
        h1 = uld_asm(src, 24);
        l2 = uld_asm(src, 32);
        h2 = uld_asm(src, 40);
        l3 = uld_asm(src, 48);
        h3 = uld_asm(src, 56);
        q0 = pcpyld_asm(h0, l0);
        q1 = pcpyld_asm(h1, l1);
        q2 = pcpyld_asm(h2, l2);
        q3 = pcpyld_asm(h3, l3);
        sq_asm(dst, q0);
        sq_asm((u128 *)dst + 1, q1);
        sq_asm((u128 *)dst + 2, q2);
        sq_asm((u128 *)dst + 3, q3);
        src += 64;
        dst += 64;
    }
    if (count & 32) {
        unsigned long l0, h0, l1, h1;
        u128 q0, q1;

        l0 = uld_asm(src, 0);
        h0 = uld_asm(src, 8);
        l1 = uld_asm(src, 16);
        h1 = uld_asm(src, 24);
        q0 = pcpyld_asm(h0, l0);
        q1 = pcpyld_asm(h1, l1);
        sq_asm(dst, q0);
        sq_asm((u128 *)dst + 1, q1);
        count -= 32;
        dst += 32;
        src += 32;
    }
    if (count & 16) {
        unsigned long l0, h0;
        u128 q0;

        count -= 16;
        l0 = uld_asm(src, 0);
        h0 = uld_asm(src, 8);
        q0 = pcpyld_asm(h0, l0);
        sq_asm(dst, q0);
        src += 16;
        dst += 16;
    }
    if (count & 8) {
        *(unsigned long *)dst = uld_asm(src, 0);
        count -= 8;
        src += 8;
        dst += 8;
    }
    if (count & 4) {
        *(unsigned int *)dst = ulw_asm(src);
        count -= 4;
        src += 4;
        dst += 4;
    }
last_bytes:
    if (count == 0)
        return;
    if (count == 1)
        goto copy_1;
    if (count != 2) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        return;
    }
    dst[0] = src[0];
    dst[1] = src[1];
}
