#pragma once
// AI system bump allocator (ai/aistate_unk.cpp).

#include "../../nu2api/nucore/common.h"

void *AISysBufferAlloc(VARIPTR *cursor, VARIPTR *end, i32 size);
