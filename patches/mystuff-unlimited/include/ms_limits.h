#pragma once

#if defined(PANASONIC_VS7VQ21A)
#define MS_MAX_FILE_SIZE 0xFF0000
#else
#define MS_MAX_FILE_SIZE_SHIFT 20
#define MS_MAX_FILE_SIZE (0xFF << MS_MAX_FILE_SIZE_SHIFT)
#endif
