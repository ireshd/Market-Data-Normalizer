#include "market_data_normalizer.h"

namespace market_data {

MarketDataNormalizer::MarketDataNormalizer()
    : stats_({0, 0, 0, 0, 0})
{
    reset();
}

MarketDataNormalizer::~MarketDataNormalizer() {
}

std::vector<uint8_t> MarketDataNormalizer::processTick(
    const std::vector<uint8_t>& raw_message) {
    
    // Stage 1: Parse
    auto parse_status = parser_.parseMessage(raw_message);
    if (parse_status != PipelineStatus::READY) {
        stats_.parse_errors++;
        return {};
    }
    
    stats_.ticks_processed++;
    
    // Stage 2: Normalize
    const auto& raw_tick = parser_.getParsedTick();
    latest_normalized_tick_ = normalizer_.normalize(raw_tick);
    
    if (!latest_normalized_tick_.valid) {
        stats_.normalization_errors++;
        return {};
    }
    
    stats_.ticks_normalized++;
    
    // Stage 3: Format
    auto formatted = formatter_.format(latest_normalized_tick_);
    stats_.ticks_formatted++;
    
    return formatted;
}

std::vector<std::vector<uint8_t>> MarketDataNormalizer::processBatch(
    const std::vector<std::vector<uint8_t>>& raw_messages) {
    
    std::vector<std::vector<uint8_t>> results;
    results.reserve(raw_messages.size());
    
    for (const auto& message : raw_messages) {
        auto formatted = processTick(message);
        if (!formatted.empty()) {
            results.push_back(std::move(formatted));
        }
    }
    
    return results;
}

PipelineStatus MarketDataNormalizer::processByteStream(uint8_t byte) {
    // Incremental processing for streaming input
    auto status = parser_.parseByte(byte);
    
    if (status == PipelineStatus::READY && parser_.isTickReady()) {
        return processPipeline();
    }
    
    return status;
}

PipelineStatus MarketDataNormalizer::processPipeline() {
    // Complete the pipeline processing
    const auto& raw_tick = parser_.getParsedTick();
    latest_normalized_tick_ = normalizer_.normalize(raw_tick);
    
    if (!latest_normalized_tick_.valid) {
        return PipelineStatus::ERROR;
    }
    
    return PipelineStatus::READY;
}

void MarketDataNormalizer::resetStatistics() {
    stats_ = {0, 0, 0, 0, 0};
}

void MarketDataNormalizer::reset() {
    parser_.reset();
    normalizer_.reset();
    latest_normalized_tick_.valid = false;
}

} // namespace market_data

