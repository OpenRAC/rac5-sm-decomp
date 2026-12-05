    unsigned int s;

    D_00391AFC = func_0E57D0(0x10, 1, 0xE);
    D_00391B00 = func_0E57D0(0x10, 3, 7);
    s = (D_002073A0 & 0xF800FFFFu) | ((unsigned int)D_00297DC0[0x1E0 / 4] << 16);
    D_002073A0 = s;
    D_00207308 = func_06E420(s);
    D_002073A4 = (D_002073A4 & 0xF800FFFFu) | ((unsigned int)D_00297DC0[0x30 / 4] << 16);
    if (D_00207340[0] == -1)
        D_00207340[0] = func_0FCB00(((unsigned int)D_00297DC0[0x14C / 4] << 16) | 0x80001041u);
    if (D_00207340[1] == -1)
        D_00207340[1] = func_0FCB00(((unsigned int)D_00297DC0[0x28C / 4] << 16) | 0x80001041u);
