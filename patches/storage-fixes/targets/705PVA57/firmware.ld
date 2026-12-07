/* FAT file system */
PROVIDE(fat_get_total_space = 0xA05DD108);
PROVIDE(fat_requests = 0xB04ABE1C);
PROVIDE(fat_request_alloc = 0xA05DCD60);
PROVIDE(fat_find_device = 0xA05DBFEC);
PROVIDE(fat_request_send = 0xA05DE538);
PROVIDE(fat_request_wait = 0xA05DCDB8);

/* RTFS */
PROVIDE(pc_memory_init = 0xA05D37A4);
PROVIDE(pc_validate_driveno = 0xA05CA118);
PROVIDE(check_media = 0xA05CA560);
PROVIDE(pc_drno2dr = 0xA05D2624);
PROVIDE(pc_read_blk = 0xA05D87D0);
PROVIDE(pc_write_blk = 0xA05D877C);
PROVIDE(pc_free_buf = 0xA05D8710);
PROVIDE(pc_faxx = 0xA05D2358);
PROVIDE(pc_cl2sector = 0xA05D3138);
PROVIDE(pc_sec2cluster = 0xA05D326C);

/* FFS */
PROVIDE(ffs_sector_data_size = 0xB0490DE6);
PROVIDE(FFS_get_used_space_by_type = 0xA0731F80);
PROVIDE(FFS_get_free_space_by_type = 0xA073218C);
