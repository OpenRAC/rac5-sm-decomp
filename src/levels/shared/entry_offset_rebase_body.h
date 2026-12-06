    unsigned int count = 0;
    while (count < limit) {
        unsigned int value = *entry;
        int more;

        if (!value)
            more = 0;
        else {
            *entry = ENTRY_REBASE_BASE + value;
            more = 1;
        }
        ++entry;
        if (!more)
            break;
        ++count;
    }
    return count;
