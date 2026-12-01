/**
 * @file emac_counters.h
 *
 */

#ifndef EMAC_GD32_EMAC_COUNTERS_H_
#define EMAC_GD32_EMAC_COUNTERS_H_

#include <cstdint>

namespace emac::eth::globals {
struct Counters {
    uint32_t sent;
    uint32_t send_busy;
    uint32_t received;
};
extern struct Counters counter;
} // namespace emac::eth::globals

#endif // EMAC_GD32_EMAC_COUNTERS_H_
