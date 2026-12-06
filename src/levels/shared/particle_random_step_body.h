    int divisor = 11;
    int value = rand();
    int step = value % divisor + 14;
    part->phase = ((unsigned int)part->phase - step) % 255U;
    func_0E3650(part);
