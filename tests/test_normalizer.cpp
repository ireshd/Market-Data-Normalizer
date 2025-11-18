#include "normalizer.h"
#include "test_helpers.h"

TEST(normalizer) {
    market_data::Normalizer normalizer;
    
    // Test fixed-point conversion
    double price = 100.50;
    auto fixed = market_data::Normalizer::toFixedPoint(price);
    double recovered = market_data::Normalizer::fromFixedPoint(fixed);
    
    ASSERT_TRUE(std::abs(recovered - price) < 0.01);
    
    // Test normalization
    market_data::RawTick raw_tick;
    raw_tick.symbol_id = 100;
    raw_tick.bid_price = 10000;
    raw_tick.ask_price = 10010;
    raw_tick.bid_size = 1000;
    raw_tick.ask_size = 500;
    raw_tick.side = market_data::Side::BID;
    raw_tick.timestamp = 1234567890;
    
    auto normalized = normalizer.normalize(raw_tick);
    
    ASSERT_TRUE(normalized.valid);
    ASSERT_EQ(normalized.symbol_id, raw_tick.symbol_id);
    ASSERT_EQ(normalized.side, raw_tick.side);
}

