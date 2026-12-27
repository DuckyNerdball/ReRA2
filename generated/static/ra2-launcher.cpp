#include "../../web/static_data.hpp"
#include "ra2-launcher.inc"
extern "C" uint32_t regionSize(uint32_t id) {
    switch (id) {
    case 0: return ra2_launcher::size;
    default: return 0;
    }
}
extern "C" uint32_t initializeData(uint32_t id) {
    switch (id) {
    case 0: ra2_launcher::initialize(); return ra2_launcher::size;
    default: return 0;
    }
}
