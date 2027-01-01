
#pragma once
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace ta::engine {
	inline constexpr std::size_t kCacheLineSize = 64;
	inline constexpr uint16_t kEventAbiVersion = 1;
    inline constexpr uint16_t kCommandAbiVersion=1;

	using account_id = uint64_t;
	using order_id = uint64_t;
	using client_order_id = uint64_t;
	using trade_id = uint64_t;
	using qty = uint64_t;
	using seqnum = uint64_t;
	using timestamp_ns = uint64_t;
	using symbol_id = uint32_t;
	using price = int64_t;
	using amount = int64_t;

	inline constexpr account_id k_invalid_account_id = 0;
	inline constexpr order_id k_invalid_order_id = 0;
	inline constexpr client_order_id k_invalid_client_order_id = 0;
	inline constexpr symbol_id k_invalid_symbol_id = 0;
	inline constexpr price k_invalid_price = 0;
	inline constexpr seqnum k_invalid_seq = 0;

	enum class CommandType : uint8_t {
		None=0, New_order=1, Cancel=2, Modify=3
	};
	enum class Side : uint8_t {
		Buy=0, Sell=1
	};
	enum class OrderType : uint8_t {
	  Limit=0, Market=1
	};

	enum class OrderFlags : uint8_t {
		None = 0,
		PostOnly = 1u << 0,
		ImmediateOrCancel = 1u << 1,
		FillOrKill = 1u << 2,
		ReduceOnly = 1u << 3
	};

	enum class RejectReason : uint8_t {
		None=0,
		AbiMismatch=1,
		UnknownCommand=2,
        UnknownAccount=3,
		InvalidSymbol=4,
		InvalidQty=5,
		InvalidPrice=6,
		InsufficientMargin=7,
		InsufficientAsset=8,
		OrderNotFound=9,
        DuplicateOrderId=10,
		ReduceOnlyViolation=11,
        PostOnlyWouldCross=12,
		FillOrKillUnavailable=13
	};

	[[nodiscard]] constexpr OrderFlags operator|(OrderFlags lhs, OrderFlags rhs)noexcept {
		return static_cast<OrderFlags>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
	}

	[[nodiscard]] constexpr OrderFlags operator&(OrderFlags lhs, OrderFlags rhs)noexcept {
		return static_cast<OrderFlags>(static_cast<uint8_t>(lhs) & static_cast<uint8_t>(rhs));
	}

	[[nodiscard]] constexpr bool has_flags(OrderFlags test, OrderFlags flag)noexcept {
		return (test & flag) != orderflags::None;
	}

	template<typename T>
	constexpr void assert_enum() {
		static_assert(std::is_enum_v<T>);
		static_assert(std::is_standard_layout_v<T>);
		static_assert(sizeof(T) == 1);
	}
	inline void assert_enum_contracts() noexcept {
		assert_enum<Side>();
		assert_enum<OrderType>();
		assert_enum<OrderFlags>();
		assert_enum<RejectReason>();
		assert_enum<CommandType>();
	}
}
