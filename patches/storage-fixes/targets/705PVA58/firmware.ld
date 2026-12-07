/* FAT file system */
PROVIDE(fat_get_total_space = 0xA05DD12C);
PROVIDE(fat_requests = 0xB04ABE1C);
PROVIDE(fat_request_alloc = 0xA05DCD84);
PROVIDE(fat_find_device = 0xA05DC010);
PROVIDE(fat_request_send = 0xA05DE55C);
PROVIDE(fat_request_wait = 0xA05DCDDC);

/* RTFS */
PROVIDE(pc_memory_init = 0xA05D37C8);
PROVIDE(pc_validate_driveno = 0xA05CA13C);
PROVIDE(check_media = 0xA05CA584);
PROVIDE(pc_drno2dr = 0xA05D2648);
PROVIDE(pc_read_blk = 0xA05D87F4);
PROVIDE(pc_write_blk = 0xA05D87A0);
PROVIDE(pc_free_buf = 0xA05D8734);
PROVIDE(pc_faxx = 0xA05D237C);
PROVIDE(pc_cl2sector = 0xA05D315C);
PROVIDE(pc_sec2cluster = 0xA05D3290);

/* FFS */
PROVIDE(ffs_sector_data_size = 0xB0490DE6);
PROVIDE(FFS_get_used_space_by_type = 0xA0731F80);
PROVIDE(FFS_get_free_space_by_type = 0xA073218C);
