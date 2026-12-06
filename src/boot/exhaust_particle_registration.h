    PAR_System system;
    unsigned int flags;
    unsigned int bloom_flags;

    flags = ((unsigned int)layer << 27) | ((unsigned int)count << 16);
    flags = flags | ((unsigned int)color_key << 14);
    flags = flags | ((unsigned int)alpha_key << 13);
    bloom_flags = ((unsigned int)bloom << 10) | 0x1000u;
    flags = flags | bloom_flags;
    flags = flags | ((unsigned int)blend << 6);
    flags = flags | 5u;

    PAR_CreateSystemInternal__FP10PAR_SystemUiPFPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_iiiiPFP9PAR_Group_v(
        &system, flags, (void *)EXHAUST_UPDATE, EXHAUST_STRIDE, 0, -1, 0);
    return PAR_RegisterSystem__FPC10PAR_System(&system);
