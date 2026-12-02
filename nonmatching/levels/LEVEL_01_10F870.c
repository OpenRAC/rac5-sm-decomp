/* TJZIP dictionary-code parser at LEVEL_01.REL:0x10F870.
 * Adapted from nonmatching/boot/TJZIP_ParseDictionaryCode__FPPUcT0PUi.c.
 * The 940-byte pinned body links exactly at LEVEL_01 and at the other
 * 19 placements with reviewed callback, refill-threshold and CRC table
 * addresses. Their ordinary links first differ at +0x04. Reopen when
 * the three data roles and the callback's pointer return are integrated.
 */
typedef unsigned char u8;

extern u8 *(*g_pCallback)(u8 *lim) __asm__("D_00206D84");
extern u8 *g_pCallbackAt __asm__("D_00206D88");
extern unsigned g_signatureTable[] __asm__("D_00217140");

unsigned func_10F870(u8 **src, u8 **dst, unsigned *crc)
{
    u8 *out;
    u8 *q;
    unsigned len;
    unsigned dist;
    unsigned lit;
    unsigned b0;
    unsigned b1;
    unsigned b2;
    unsigned b3;
    unsigned b4;
    unsigned b5;
    unsigned c2;
    unsigned i;

    len = 0;
    dist = 0;
    lit = 0;
    out = *dst;
    b0 = **src;
    (*src)++;
    q = *src;
    if (g_pCallback != 0) {
        if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
            g_pCallbackAt = g_pCallback(g_pCallbackAt);
        }
    }
    b1 = **src;
    (*src)++;
    q = *src;
    if (g_pCallback != 0) {
        if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
            g_pCallbackAt = g_pCallback(g_pCallbackAt);
        }
    }
    if ((b0 & 0xE0) < 0xC0) {
        len = (b0 >> 5) + 4;
        dist = ((b0 << 6) & 0x300) | b1;
        lit = b0 & 3;
    } else if ((b0 & 0xE0) == 0xC0) {
        c2 = **src;
        (*src)++;
        q = *src;
        if (g_pCallback != 0) {
            if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                g_pCallbackAt = g_pCallback(g_pCallbackAt);
            }
        }
        len = (b0 & 0x1F) + 4;
        dist = ((b1 << 6) & 0x3F00) | c2;
        lit = b1 & 3;
    } else if ((b0 & 0xE0) == 0xE0) {
        b2 = **src;
        (*src)++;
        q = *src;
        if (g_pCallback != 0) {
            if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                g_pCallbackAt = g_pCallback(g_pCallbackAt);
            }
        }
        len = (b0 & 0x0F) + 3;
        if (len > 3) {
            dist = ((b0 & 0x10) << 10) | ((b1 & 0xFC) << 6) | b2;
            lit = b1 & 3;
        } else {
            len = b1 + 0x12;
            b3 = **src;
            (*src)++;
            q = *src;
            if (g_pCallback != 0) {
                if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                    g_pCallbackAt = g_pCallback(g_pCallbackAt);
                }
            }
            if (len > 0x12) {
                dist = ((b0 & 0x10) << 10) | ((b2 & 0xFC) << 6) | b3;
                lit = b2 & 3;
            } else {
                b4 = **src;
                (*src)++;
                q = *src;
                if (g_pCallback != 0) {
                    if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                        g_pCallbackAt = g_pCallback(g_pCallbackAt);
                    }
                }
                b5 = **src;
                (*src)++;
                q = *src;
                if (g_pCallback != 0) {
                    if (g_pCallbackAt != 0 && q >= g_pCallbackAt - 0x20) {
                        g_pCallbackAt = g_pCallback(g_pCallbackAt);
                    }
                }
                len = (b2 << 8) | b3;
                dist = ((b0 & 0x10) << 10) | ((b4 & 0xFC) << 6) | b5;
                lit = b4 & 3;
            }
        }
    }
    out -= dist;
    for (i = 0; i < len; i++) {
        **dst = *out;
        *crc = (*crc >> 8) ^ g_signatureTable[*out ^ (*crc & 0xFF)];
        out++;
        (*dst)++;
    }
    return lit;
}
