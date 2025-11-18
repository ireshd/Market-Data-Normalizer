#include "tick_parser.h"
#include "test_helpers.h"
#include <cstring>

TEST(tick_parser) {
    market_data::TickParser parser;
    
    // Test reset
    parser.reset();
    ASSERT_TRUE(parser.getStatus() == market_data::PipelineStatus::IDLE);
    ASSERT_FALSE(parser.isTickReady());
    
    // Create a test raw tick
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
    
    // Test parsing
    auto status = parser.parseMessage(message);
    ASSERT_TRUE(status == market_data::PipelineStatus::READY);
    ASSERT_TRUE(parser.isTickReady());
    
    // Verify parsed tick
    const auto& parsed = parser.getParsedTick();
    ASSERT_EQ(parsed.symbol_id, test_tick.symbol_id);
    ASSERT_EQ(parsed.bid_price, test_tick.bid_price);
    ASSERT_EQ(parsed.ask_price, test_tick.ask_price);
}

