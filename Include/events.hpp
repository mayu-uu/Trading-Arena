#pragma once
#include <cstdint>
#include <type_traits>
#include "types.hpp"

namespace ta::engine {
	enum class EventType : uint8_t{
		None = 0,
		OrderAccepted = 1,
		OrderRejected = 2,
		TradeExecuted = 3,
		OrderCancelled = 4,
		OrderModified = 5
	};
	enum class CancelReason : uint8_t {
		None = 0,
		UserRequested = 1,
		IocRemainder = 2,
		SelfTradePrevention = 3,
		SystemCancel = 4
	};
	struct OrderAcceptedEvent {
		account_id AccountId{ 0 };
		client_order_id ClientOrderId{ 0 };
		order_id OrderId{ 0 };
		price PriceTicks{ 0 };
		qty Qty{ 0 };
		Side side = Side::Buy;
		OrderType order = OrderType::Limit;
		OrderFlags flag = OrderFlags::None;
		uint8_t pad[8]{};
	};
	struct OrderRejectEvent {
		account_id AccountId{ 0 };
		client_order_id ClientOrderId{ 0 };
		order_id OrderId{ 0 };
		RejectReason reason = RejectReason::None;
		uint8_t pad[7]{};
	};
	struct TradeExecutedEvent {
		account_id AccountId{ 0 };
		client_order_id ClientOrderId{ 0 };
		order_id MakerOrderId{ 0 };
		order_id TakerOrderId{ 0 };
		qty Qty{ 0 };
		Side TakerSide{ Side::Buy };
		uint8_t TakerFullyFilled{ 0 };
		uint8_t MakerFullyFilled{ 0 };
		uint8_t pad[5]{};
	};
	struct OrderCancelledEvent {
		account_id Accountid{ 0 };
		client_order_id ClientOrderId{ 0 };
		order_id OrderId{ 0 };
		qty CancelQty{ 0 };
		CancelReason reason{ CancelReason::None };
		uint8_t pad[7]{};
	};
	struct ModifyOrderEvent {
		account_id AccountId{ 0 };
		client_order_id ClientOrderId{ 0 };
		order_id OrderId{ 0 };
		qty NewQty{ 0 };
		price NewPrice{ 0 };
		uint8_t pad[8]{};
	};
	struct alignas(64) Event {
		timestamp_ns engine_ts_ns{ 0 };
		uint64_t seq_num{ 0 };
		symbol_id SymbolId{ 0 };
		uint16_t abi_version{ kEventAbiVersion };
		EventType eventtype{ EventType::None };
		union Payload {
			OrderAcceptedEvent accept;
			OrderRejectEvent reject;
			TradeExecutedEvent trade;
			OrderCancelledEvent cancel;
			ModifyOrderEvent modify;
		}payload;
		uint8_t pad[1]{};
	};
	static_assert(sizeof(OrderAcceptedEvent) == 56);
	static_assert(sizeof(OrderRejectEvent) == 32);
	static_assert(sizeof(TradeExecutedEvent) == 48);
	static_assert(sizeof(OrderCancelledEvent) == 40);
	static_assert(sizeof(ModifyOrderEvent) == 48);
	static_assert(std::is_trivially_copyable_v<Event>);
	static_assert(std::is_standard_layout_v<Event>);
	static_assert(sizeof(Event) == 128);
}