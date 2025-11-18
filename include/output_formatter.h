#ifndef OUTPUT_FORMATTER_H
#define OUTPUT_FORMATTER_H

#include "types.h"
#include <vector>
#include <cstddef>

namespace market_data {

/**
 * Output Formatter - Stage 3 of the pipeline
 * 
 * Packages normalized fields into a compact internal frame used by
 * downstream trading-strategy blocks. Can optionally stream output
 * over UART/FIFO for host analysis.
 */
class OutputFormatter {
public:
    OutputFormatter();
    ~OutputFormatter();

    // Format a normalized tick into output frame
    std::vector<uint8_t> format(const NormalizedTick& normalized_tick);

    // Format multiple ticks into batch output
    std::vector<uint8_t> formatBatch(const std::vector<NormalizedTick>& ticks);

    // Parse formatted output back to normalized tick (for verification)
    NormalizedTick parseFormatted(const std::vector<uint8_t>& formatted);

    // Get frame size in bytes
    static constexpr size_t getFrameSize() { return FRAME_SIZE; }

    // Enable/disable UART output streaming
    void enableUARTStream(bool enable) { uart_stream_enabled_ = enable; }
    bool isUARTStreamEnabled() const { return uart_stream_enabled_; }

private:
    static constexpr size_t FRAME_SIZE = 16; // 16 bytes per frame
    
    bool uart_stream_enabled_;
    
    // Helper methods
    void packFrame(const NormalizedTick& tick, uint8_t* buffer);
    void unpackFrame(const uint8_t* buffer, NormalizedTick& tick);
};

} // namespace market_data

#endif // OUTPUT_FORMATTER_H

