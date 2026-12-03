#pragma once
#include <stdint.h>
#include "PfeCategory.h"

const uint32_t PFE_MAX_FILES = 1000;
const uint32_t PFE_MAX_SUBFOLDERS = 5;

uint32_t PfeListSubfolders(const PfeCategory &category, uint16_t *ids);
uint32_t PfeListFiles(uint16_t folder, uint16_t *ids);
bool PfeDeleteFile(uint16_t id);
