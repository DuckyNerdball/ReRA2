#include "../../web/static_data.hpp"
#include "ra2.inc"
#include "server.inc"
extern "C" uint32_t regionSize(uint32_t id) {
    switch (id) {
    case 0: return ra2::size;
    case 1: return server::size;
    default: return 0;
    }
}
extern "C" uint32_t initializeData(uint32_t id) {
    switch (id) {
    case 0: ra2::initialize(); return ra2::size;
    case 1: server::initialize(); return server::size;
    default: return 0;
    }
}
