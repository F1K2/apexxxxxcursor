// Memory.cpp - Definitions of global variables
#include "Memory.hpp"

// Define global variables ONCE
uintptr_t virtualaddy = 0;
uintptr_t cr3 = 0;

namespace mem {
    HANDLE driver_handle = nullptr;
    INT32 process_id = 0;
}