#include "../../web/static_data.hpp"
#include "yuri-launcher.inc"
extern "C" uint32_t regionSize(uint32_t id) {
    switch (id) {
    case 0: return yuri_launcher::size;
    default: return 0;
    }
}
extern "C" uint32_t initializeData(uint32_t id) {
    switch (id) {
    case 0: yuri_launcher::initialize(); return yuri_launcher::size;
    default: return 0;
    }
}
