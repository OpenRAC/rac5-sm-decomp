    unsigned int key[4];

    flags = (flags & ~3u) | 1u;
    flags = (flags & ~0x3Cu) | 0x18u;
    func_096948(key, flags, (unsigned int)D_0006E480, 0x28, 0, -1, 0);
    return func_096B20(key);
