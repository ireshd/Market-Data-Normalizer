#ifndef TYPES_H
#define TYPES_H

#include <cstdint>
#include <cstddef>

namespace market_data {

// Fixed-point price type (32-bit with 8 fractional bits)
// Range: -8,388,608.00 to 8,388,607.996875
using Price = int32_t;
constexpr int PRICE_FRACTIONAL_BITS = 8;
constexpr Price PRICE_SCALE = 1 << PRICE_FRACTIONAL_BITS;

// Fixed-point size type (32-bit with no fractional bits)
using Size = int32_t;

// Symbol identifier
using SymbolId = uint16_t;

// Side enumeration
enum class Side : uint8_t {
    BID = 0,
    ASK = 1
};

// Timestamp (microseconds since epoch)
using Timestamp = uint64_t;

// Raw tick message structure (as received from feed)
struct RawTick {
    SymbolId symbol_id;
    Price bid_price;
    Price ask_price;
    Size bid_size;
    Size ask_size;
    Side side;
    Timestamp timestamp;
};

// Normalized tick structure (internal representation)
struct NormalizedTick {
    SymbolId symbol_id;
    Price normalized_price;
    Size normalized_size;
    Side side;
    Timestamp normalized_timestamp;
    bool valid;
};

// Pipeline status
enum class PipelineStatus {
    IDLE,
    PARSING,
    NORMALIZING,
    FORMATTING,
    READY,
    ERROR
};

} // namespace market_data

#endif // TYPES_H

