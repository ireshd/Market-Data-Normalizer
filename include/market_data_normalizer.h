#ifndef MARKET_DATA_NORMALIZER_H
#define MARKET_DATA_NORMALIZER_H

#include "tick_parser.h"
#include "normalizer.h"
#include "output_formatter.h"
#include "types.h"
#include <vector>
#include <cstddef>

namespace market_data {

/**
 * Market Data Normalizer - Complete 3-stage pipeline
 * 
 * Orchestrates the complete pipeline: Tick Parser -> Normalizer -> Output Formatter
 * Provides high-level interface for processing market data streams.
 */
class MarketDataNormalizer {
public:
    MarketDataNormalizer();
    ~MarketDataNormalizer();

    // Process a single raw tick message
    std::vector<uint8_t> processTick(const std::vector<uint8_t>& raw_message);

    // Process a batch of raw tick messages
    std::vector<std::vector<uint8_t>> processBatch(
        const std::vector<std::vector<uint8_t>>& raw_messages);

    // Process a stream of bytes (incremental parsing)
    PipelineStatus processByteStream(uint8_t byte);

    // Get the latest normalized tick
    const NormalizedTick& getLatestNormalizedTick() const {
        return latest_normalized_tick_;
    }

    // Get pipeline statistics
    struct Statistics {
        size_t ticks_processed;
        size_t ticks_normalized;
        size_t ticks_formatted;
        size_t parse_errors;
        size_t normalization_errors;
    };

    const Statistics& getStatistics() const { return stats_; }
    void resetStatistics();

    // Reset pipeline state
    void reset();

private:
    TickParser parser_;
    Normalizer normalizer_;
    OutputFormatter formatter_;
    
    NormalizedTick latest_normalized_tick_;
    Statistics stats_;
    
    // Pipeline processing
    PipelineStatus processPipeline();
};

} // namespace market_data

#endif // MARKET_DATA_NORMALIZER_H

