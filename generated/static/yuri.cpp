#include "../../web/static_data.hpp"
#include "yuri.inc"
#include "server.inc"
extern "C" uint32_t regionSize(uint32_t id) {
    switch (id) {
    case 0: return yuri::size;
    case 1: return server::size;
    default: return 0;
    }
}
extern "C" uint32_t initializeData(uint32_t id) {
    switch (id) {
    case 0: yuri::initialize(); return yuri::size;
    case 1: server::initialize(); return server::size;
    default: return 0;
    }
}
