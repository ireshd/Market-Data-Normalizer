#include "market_data_normalizer.h"
#include "test_helpers.h"
#include <cstring>

TEST(market_data_normalizer) {
    market_data::MarketDataNormalizer normalizer;
    
    // Create test raw tick
    market_data::RawTick test_tick;
    test_tick.symbol_id = 100;
    test_tick.bid_price = 10000;
    test_tick.ask_price = 10010;
    test_tick.bid_size = 1000;
    test_tick.ask_size = 500;
    test_tick.side = market_data::Side::BID;
    test_tick.timestamp = 1234567890;
    
    // Convert to message buffer
    std::vector<uint8_t> message(sizeof(market_data::RawTick));
    std::memcpy(message.data(), &test_tick, sizeof(market_data::RawTick));
    
    // Test processing
    auto formatted = normalizer.processTick(message);
    ASSERT_FALSE(formatted.empty());
    
    // Test statistics
    const auto& stats = normalizer.getStatistics();
    ASSERT_TRUE(stats.ticks_processed > 0);
    ASSERT_TRUE(stats.ticks_normalized > 0);
    ASSERT_TRUE(stats.ticks_formatted > 0);
    
    // Test latest normalized tick
    const auto& normalized = normalizer.getLatestNormalizedTick();
    ASSERT_TRUE(normalized.valid);
}

