    int length;
    int extra;
    if (!text) return 0;
    length = 0;
    while (text[length]) {
        if (((unsigned char)text[length] ^ 0x95) == 0) {
            ++length;
            extra = 0;
            DECODE_TEXT_SEQUENCE((unsigned char *)(text + length), &extra);
            length += extra;
        } else {
            ++length;
        }
    }
    return length;
