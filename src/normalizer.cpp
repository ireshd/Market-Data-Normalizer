#include "normalizer.h"
#include <cmath>

namespace market_data {

Normalizer::Normalizer()
    : timestamp_offset_(0)
{
    initializeSymbolMapping();
}

Normalizer::~Normalizer() {
}

NormalizedTick Normalizer::normalize(const RawTick& raw_tick) {
    NormalizedTick normalized;
    
    normalized.symbol_id = raw_tick.symbol_id;
    normalized.side = raw_tick.side;
    
    // Normalize price based on side (use bid or ask)
    Price raw_price = (raw_tick.side == Side::BID) 
        ? raw_tick.bid_price 
        : raw_tick.ask_price;
    normalized.normalized_price = normalizePrice(raw_price, raw_tick.side);
    
    // Normalize size
    Size raw_size = (raw_tick.side == Side::BID)
        ? raw_tick.bid_size
        : raw_tick.ask_size;
    normalized.normalized_size = normalizeSize(raw_size);
    
    // Normalize timestamp
    normalized.normalized_timestamp = normalizeTimestamp(raw_tick.timestamp);
    
    // Apply symbol indexing
    normalized.symbol_id = getSymbolIndex(raw_tick.symbol_id);
    
    normalized.valid = true;
    
    return normalized;
}

Price Normalizer::toFixedPoint(double price) {
    return static_cast<Price>(std::round(price * PRICE_SCALE));
}

double Normalizer::fromFixedPoint(Price fixed_price) {
    return static_cast<double>(fixed_price) / PRICE_SCALE;
}

uint16_t Normalizer::getSymbolIndex(SymbolId symbol_id) {
    // Simplified symbol indexing - direct mapping
    // In a real implementation, this could use a hash table or lookup table
    return static_cast<uint16_t>(symbol_id);
}

void Normalizer::reset() {
    timestamp_offset_ = 0;
}

void Normalizer::initializeSymbolMapping() {
    // Initialize symbol mapping if needed
}

Price Normalizer::normalizePrice(Price raw_price, Side side) {
    // Convert to fixed-point if needed, or apply normalization rules
    // For now, assume raw_price is already in appropriate format
    return raw_price;
}

Size Normalizer::normalizeSize(Size raw_size) {
    // Apply size normalization rules (e.g., rounding, clipping)
    return raw_size;
}

Timestamp Normalizer::normalizeTimestamp(Timestamp raw_timestamp) {
    // Align timestamp (e.g., round to microsecond boundaries)
    if (timestamp_offset_ == 0) {
        timestamp_offset_ = raw_timestamp;
    }
    return raw_timestamp - timestamp_offset_;
}

} // namespace market_data

