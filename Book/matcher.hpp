#pragma once
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
#include "commands.hpp"
#include "events.hpp"
#include "sinks.hpp"
#include "types.hpp"
namespace ta::engine{
    
struct RestingOrder {
    order_id id{k_invalid_order_id};
    account_id account{k_invalid_account_id};
    client_order_id client_order{k_invalid_client_order_id};
    price price_ticks{k_invalid_price};
    qty open_qty{0};
    timestamp_ns ts_ns{0};
    Side side{Side::Buy};
    OrderFlags flags{OrderFlags::None};
};

struct OrderKey{
    price price_ticks{k_invalid_price};
    timestamp_ns ts_ns{0};
};

struct BidCompare{
    constexpr bool operator()(const OrderKey& a,const OrderKey& b)const noexcept{
        if(a.price_ticks!=b.price_ticks){
            return a.price_ticks>b.price_ticks;
        }
        return a.ts_ns<b.ts_ns;
    }
};

struct AskCompare{
    constexpr bool operator()(const OrderKey& a,const OrderKey& b)const noexcept{
        if(a.price_ticks!=b.price_ticks){
            return a.price_ticks<b.price_ticks;
        }
        return a.ts_ns<b.ts_ns;
    }
};

class OrderBook {
public:
    explicit OrderBook(symbol_id symbol, IEventSink& sink) noexcept
        : symbol_(symbol), sink_(sink) {}

    void on_new_order(const NewOrderCmd& cmd, timestamp_ns ts_ns) noexcept;
    void on_cancel(const CancelCmd& cmd, timestamp_ns ts_ns) noexcept;
    void on_modify(const ModifyCmd& cmd, timestamp_ns ts_ns) noexcept;

    [[nodiscard]] price best_bid() const noexcept;
    [[nodiscard]] price best_ask() const noexcept;
    [[nodiscard]] std::size_t order_count() const noexcept { return order_index_.size(); }
    [[nodiscard]] seqnum last_seqnum() const noexcept { return next_seq_ - 1; }

private:
    using LevelQueue=std::list<RestingOrder>;

    struct OrderLocation {
        Side side{Side::Buy};
        price price_ticks{k_invalid_price};
        LevelQueue::iterator iter{};
    };

    symbol_id symbol_;
    IEventSink& sink_;
    seqnum next_seq_{1};
    std::map<OrderKey,LevelQueue,BidCompare> bids_;
    std::map<OrderKey,LevelQueue,AskCompare> asks_;
    std::unordered_map<order_id, OrderLocation> order_index_;

    [[nodiscard]] bool has_enough_liquidity(Side taker_side, price limit_price, qty required_qty) const noexcept;
    void match_order(RestingOrder& taker, OrderType type, timestamp_ns ts_ns) noexcept;
    void insert_resting(const RestingOrder& order) noexcept;
    void erase_resting(order_id id) noexcept;
};
} 
