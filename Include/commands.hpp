#pragma once
#include <cstdint>
#include <type_traits>

namespace ta::engine {
	
	enum class commandtype : uint8_t {
		None , New_order , Cancel , Modify
	};
	enum class Side : uint8_t {
		Buy , Sell
	};
	enum class ordertype : uint8_t {
		limit , market
	};

	struct NewOrderCmd {
		uint64_t account_id;
		uint64_t client_order_id;
		uint64_t order_id;
		int64_t price;
		uint64_t qty;
		uint32_t symbol_id;
		Side side;
		ordertype order_type;
		uint8_t flags;
		uint8_t pad[5];
	};

	struct CancelCmd {
		uint64_t account_id;
		uint64_t client_order_id;
		uint64_t target_order_id;
		uint32_t symbol_id;
		uint8_t pad[4];
	};
    struct ModifyCmd {
    AccountId account_id{0};
    ClientOrderId client_order_id{0};
    OrderId target_order_id{0};
    PriceTicks new_price_ticks{0};
    Qty new_qty{0};
    SymbolId symbol_id{0};
    uint8_t pad[4]{};
};

	struct alignas(64) Command {
		uint64_t ingress_ts_ns;
		uint32_t symbol_id;
		uint16_t abi_version;
		commandtype type;
		uint8_t pad[1];
		union Payload {
			NewOrderCmd new_order;
			CancelCmd cancel;
            ModifyCmd modify;
		}payload;
	};
    static_assert(sizeof(NewOrderCmd) == 48);
    static_assert(sizeof(CancelCmd) == 32);
    static_assert(sizeof(ModifyCmd) == 48);
	static_assert(std::is_trivially_copyable_v<Command>);
	static_assert(std::is_standard_layout_v<Command>);
	static_assert(sizeof(Command) == 128);
}
