#include "output_formatter.h"
#include <cstring>

namespace market_data {

OutputFormatter::OutputFormatter()
    : uart_stream_enabled_(false)
{
}

OutputFormatter::~OutputFormatter() {
}

std::vector<uint8_t> OutputFormatter::format(const NormalizedTick& normalized_tick) {
    std::vector<uint8_t> frame(FRAME_SIZE, 0);
    packFrame(normalized_tick, frame.data());
    return frame;
}

std::vector<uint8_t> OutputFormatter::formatBatch(
    const std::vector<NormalizedTick>& ticks) {
    
    std::vector<uint8_t> batch;
    batch.reserve(ticks.size() * FRAME_SIZE);
    
    for (const auto& tick : ticks) {
        std::vector<uint8_t> frame = format(tick);
        batch.insert(batch.end(), frame.begin(), frame.end());
    }
    
    return batch;
}

NormalizedTick OutputFormatter::parseFormatted(const std::vector<uint8_t>& formatted) {
    NormalizedTick tick;
    
    if (formatted.size() < FRAME_SIZE) {
        tick.valid = false;
        return tick;
    }
    
    unpackFrame(formatted.data(), tick);
    return tick;
}

void OutputFormatter::packFrame(const NormalizedTick& tick, uint8_t* buffer) {
    size_t offset = 0;
    
    // Pack symbol_id (2 bytes)
    std::memcpy(buffer + offset, &tick.symbol_id, sizeof(SymbolId));
    offset += sizeof(SymbolId);
    
    // Pack normalized_price (4 bytes)
    std::memcpy(buffer + offset, &tick.normalized_price, sizeof(Price));
    offset += sizeof(Price);
    
    // Pack normalized_size (4 bytes)
    std::memcpy(buffer + offset, &tick.normalized_size, sizeof(Size));
    offset += sizeof(Size);
    
    // Pack side (1 byte)
    buffer[offset++] = static_cast<uint8_t>(tick.side);
    
    // Pack normalized_timestamp (8 bytes)
    std::memcpy(buffer + offset, &tick.normalized_timestamp, sizeof(Timestamp));
    offset += sizeof(Timestamp);
    
    // Pack valid flag (1 byte) - remainder of frame
    buffer[offset] = tick.valid ? 1 : 0;
}

void OutputFormatter::unpackFrame(const uint8_t* buffer, NormalizedTick& tick) {
    size_t offset = 0;
    
    // Unpack symbol_id (2 bytes)
    std::memcpy(&tick.symbol_id, buffer + offset, sizeof(SymbolId));
    offset += sizeof(SymbolId);
    
    // Unpack normalized_price (4 bytes)
    std::memcpy(&tick.normalized_price, buffer + offset, sizeof(Price));
    offset += sizeof(Price);
    
    // Unpack normalized_size (4 bytes)
    std::memcpy(&tick.normalized_size, buffer + offset, sizeof(Size));
    offset += sizeof(Size);
    
    // Unpack side (1 byte)
    tick.side = static_cast<Side>(buffer[offset++]);
    
    // Unpack normalized_timestamp (8 bytes)
    std::memcpy(&tick.normalized_timestamp, buffer + offset, sizeof(Timestamp));
    offset += sizeof(Timestamp);
    
    // Unpack valid flag
    tick.valid = (buffer[offset] != 0);
}

} // namespace market_data

