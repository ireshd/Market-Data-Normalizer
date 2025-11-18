#ifndef NORMALIZER_H
#define NORMALIZER_H

#include "types.h"

namespace market_data {

/**
 * Normalizer - Stage 2 of the pipeline
 * 
 * Converts price and size into fixed-point formats, aligns timestamps,
 * and applies symbol indexing. Ensures deterministic arithmetic operations.
 */
class Normalizer {
public:
    Normalizer();
    ~Normalizer();

    // Normalize a raw tick into internal representation
    NormalizedTick normalize(const RawTick& raw_tick);

    // Convert price to fixed-point representation
    static Price toFixedPoint(double price);

    // Convert fixed-point price back to double
    static double fromFixedPoint(Price fixed_price);

    // Apply symbol indexing (maps symbol ID to internal index)
    uint16_t getSymbolIndex(SymbolId symbol_id);

    // Reset normalizer state
    void reset();

private:
    // Symbol index mapping (simplified - can be expanded)
    static constexpr size_t MAX_SYMBOLS = 65536;
    
    // Timestamp normalization offset (for alignment)
    Timestamp timestamp_offset_;
    
    // Helper methods
    void initializeSymbolMapping();
    Price normalizePrice(Price raw_price, Side side);
    Size normalizeSize(Size raw_size);
    Timestamp normalizeTimestamp(Timestamp raw_timestamp);
};

} // namespace market_data

#endif // NORMALIZER_H

