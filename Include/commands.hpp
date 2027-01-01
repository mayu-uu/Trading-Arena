#pragma once

#include <cstdint>
#include <type_traits>
#include "types.hpp"

namespace ta::engine {

struct NewOrderCmd {
    account_id account{k_invalid_account_id};
    client_order_id client_order{k_invalid_client_order_id};
    order_id order{k_invalid_order_id};
    price price_ticks{k_invalid_price};
    qty quantity{0};
    symbol_id symbol{k_invalid_symbol_id};
    Side side{Side::Buy};
    OrderType type{OrderType::Limit};
    OrderFlags flags{OrderFlags::None};
    uint8_t pad[1]{};
};

struct CancelCmd {
    account_id account{k_invalid_account_id};
    client_order_id client_order{k_invalid_client_order_id};
    order_id target_order{k_invalid_order_id};
    symbol_id symbol{k_invalid_symbol_id};
    uint8_t pad[4]{};
};

struct ModifyCmd {
    account_id account{k_invalid_account_id};
    client_order_id client_order{k_invalid_client_order_id};
    order_id target_order{k_invalid_order_id};
    price new_price_ticks{k_invalid_price};
    qty new_qty{0};
    symbol_id symbol{k_invalid_symbol_id};
    uint8_t pad[4]{};
};

struct alignas(kCacheLineSize) Command {
    timestamp_ns ingress_ts_ns{0};
    symbol_id symbol{k_invalid_symbol_id};
    uint16_t abi_version{kCommandAbiVersion};
    CommandType type{CommandType::None};
    uint8_t pad[1]{};

    union Payload {
        NewOrderCmd new_order{};
        CancelCmd cancel;
        ModifyCmd modify;
    } payload{};
};

static_assert(sizeof(NewOrderCmd) == 48);
static_assert(sizeof(CancelCmd) == 32);
static_assert(sizeof(ModifyCmd) == 48);
static_assert(std::is_trivially_copyable_v<Command>);
static_assert(std::is_standard_layout_v<Command>);
static_assert(sizeof(Command) == 64);

} // namespace ta::engine
