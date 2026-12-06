    int level, capped;
    unsigned int word, base, fields, zero;
    zero = flag == 0;
    if (kind == 4) {
        level = 9;
    } else {
        capped = 3;
        if (kind < 3)
            capped = kind;
        kind = packet_value_or_zero(capped, -1);
        level = 19 - kind;
    }
    base = ((unsigned int)level << 27);
    fields = (flag << 6) | 0x7000u;
    base |= PACKET_MODE_TABLE[index] << 16;
    base |= zero << 15;
    word = base | fields | 0x19u;
    PACKET_INITIALIZE(record, word, (unsigned int)PACKET_FIRST_ADDRESS, 0x3C, 0, -1, (unsigned int)PACKET_LAST_ADDRESS);
