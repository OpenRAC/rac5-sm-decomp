
    Motion *motion = &particle->motion;
    motion->speed += particle->motion.acceleration;
    particle->position.y -= motion->speed;
    if (particle->position.y <= motion->floor) {
        if (motion->range != 0) {
            particle->position.y = motion->floor;
            func_0E7690(&particle->position, &particle->motion.direction, motion->range);
        }
        if (particle != 0) {
            if (particle == D_001F6398.record)
                D_001F6398.record = 0;
            else
                func_097840(particle);
        }
    }
