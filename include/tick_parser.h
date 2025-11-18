#ifndef TICK_PARSER_H
#define TICK_PARSER_H

#include "types.h"
#include <vector>
#include <cstddef>

namespace market_data {

/**
 * Tick Parser - Stage 1 of the pipeline
 * 
 * Implements a byte-level state machine to extract tick fields from raw message stream.
 * Extracts fields using parallelized bit-slicing and field-extraction logic.
 */
class TickParser {
public:
    TickParser();
    ~TickParser();

    // Parse a single byte from the input stream
    PipelineStatus parseByte(uint8_t byte);

    // Parse a complete message buffer
    PipelineStatus parseMessage(const std::vector<uint8_t>& message);

    // Get the current parsed tick (if parsing is complete)
    const RawTick& getParsedTick() const { return current_tick_; }
    bool isTickReady() const { return tick_ready_; }

    // Reset parser state
    void reset();

    // Get current parsing state
    PipelineStatus getStatus() const { return status_; }

private:
    RawTick current_tick_;
    bool tick_ready_;
    PipelineStatus status_;
    
    // Parsing state machine
    enum class ParseState {
        IDLE,
        READING_SYMBOL_ID,
        READING_BID_PRICE,
        READING_ASK_PRICE,
        READING_BID_SIZE,
        READING_ASK_SIZE,
        READING_SIDE,
        READING_TIMESTAMP,
        COMPLETE
    };

    ParseState parse_state_;
    size_t bytes_read_;
    size_t field_offset_;
    
    // Helper methods
    void processField(uint8_t byte);
    void extractFields(const std::vector<uint8_t>& message);
};

} // namespace market_data

#endif // TICK_PARSER_H

