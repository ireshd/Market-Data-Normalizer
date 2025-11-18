#include "market_data_normalizer.h"
#include <iostream>
#include <vector>
#include <cstdint>
#include <chrono>

using namespace market_data;

void printStatistics(const MarketDataNormalizer::Statistics& stats) {
    std::cout << "=== Pipeline Statistics ===\n";
    std::cout << "Ticks Processed: " << stats.ticks_processed << "\n";
    std::cout << "Ticks Normalized: " << stats.ticks_normalized << "\n";
    std::cout << "Ticks Formatted: " << stats.ticks_formatted << "\n";
    std::cout << "Parse Errors: " << stats.parse_errors << "\n";
    std::cout << "Normalization Errors: " << stats.normalization_errors << "\n";
    std::cout << "==========================\n";
}

std::vector<uint8_t> createSampleTick(SymbolId symbol_id, 
                                      Price bid_price, 
                                      Price ask_price,
                                      Size bid_size,
                                      Size ask_size,
                                      Side side,
                                      Timestamp timestamp) {
    RawTick tick;
    tick.symbol_id = symbol_id;
    tick.bid_price = bid_price;
    tick.ask_price = ask_price;
    tick.bid_size = bid_size;
    tick.ask_size = ask_size;
    tick.side = side;
    tick.timestamp = timestamp;
    
    std::vector<uint8_t> message(sizeof(RawTick));
    std::memcpy(message.data(), &tick, sizeof(RawTick));
    
    return message;
}

int main(int argc, char* argv[]) {
    std::cout << "Market Data Normalizer - C++ Implementation\n";
    std::cout << "==========================================\n\n";
    
    MarketDataNormalizer normalizer;
    
    // Create sample tick data
    auto timestamp = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    
    std::vector<std::vector<uint8_t>> sample_ticks;
    
    // Sample tick 1
    sample_ticks.push_back(createSampleTick(
        100,  // symbol_id
        Normalizer::toFixedPoint(100.50),  // bid_price
        Normalizer::toFixedPoint(100.75),  // ask_price
        1000,  // bid_size
        500,   // ask_size
        Side::BID,
        static_cast<Timestamp>(timestamp)
    ));
    
    // Sample tick 2
    sample_ticks.push_back(createSampleTick(
        200,  // symbol_id
        Normalizer::toFixedPoint(50.25),   // bid_price
        Normalizer::toFixedPoint(50.30),   // ask_price
        2000,  // bid_size
        1500,  // ask_size
        Side::ASK,
        static_cast<Timestamp>(timestamp + 1000)
    ));
    
    // Process ticks
    std::cout << "Processing " << sample_ticks.size() << " sample ticks...\n\n";
    
    for (size_t i = 0; i < sample_ticks.size(); ++i) {
        auto formatted = normalizer.processTick(sample_ticks[i]);
        
        if (!formatted.empty()) {
            std::cout << "Tick " << (i + 1) << " processed successfully\n";
            
            const auto& normalized = normalizer.getLatestNormalizedTick();
            std::cout << "  Symbol ID: " << normalized.symbol_id << "\n";
            std::cout << "  Normalized Price: " << normalized.normalized_price << "\n";
            std::cout << "  Normalized Size: " << normalized.normalized_size << "\n";
            std::cout << "  Side: " << (normalized.side == Side::BID ? "BID" : "ASK") << "\n";
            std::cout << "  Timestamp: " << normalized.normalized_timestamp << "\n";
            std::cout << "  Formatted Size: " << formatted.size() << " bytes\n\n";
        } else {
            std::cout << "Tick " << (i + 1) << " failed to process\n\n";
        }
    }
    
    // Print statistics
    printStatistics(normalizer.getStatistics());
    
    // Batch processing example
    std::cout << "\nBatch processing example...\n";
    auto batch_results = normalizer.processBatch(sample_ticks);
    std::cout << "Processed " << batch_results.size() << " ticks in batch\n";
    
    return 0;
}

