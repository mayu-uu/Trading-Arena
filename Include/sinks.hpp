#pragma once
#include <cstddef>
#include <span>
#include <array>
#include "events.hpp"

namespace ta::engine {
	class IEventSink {
	public : 
		virtual ~IEventSink() = 0;
		virtual void on_event(const Event& event)noexcept = 0;
		virtual void on_batch(std::span<const Event>Evts)noexcept {
			for(const auto& evt : Evts){
				on_event(evt);
			}
		}
		virtual void flush() noexcept{}
	};
	class NullEventSink final : public IEventSink {
	public : 
		void on_event(const Event&)noexcept override{}
		void on_batch(std::span<const Event>)noexcept override {}
	};
	template<std::size_t typename MaxSinks = 4>
	class StaticFanoutSink  : public IEventSink{
	private : 
		static_assert(MaxSinks > 0, "StaticFanoutSink must have at least 1 slot");
		std::array<IEventSink*, MaxSinks>sinks_{};
		std::size_t count_{ 0 };
	public :
		[[nodiscard]] bool add_sink(IEevntSink* sink) noexcept{
			if (sink == null || count_ > MaxSinks) {
				return false;
			}
			sinks_[count_++] = sink;
			return true;
		}
		[[nodiscard]] void on_event(const Event& evt)noexcept override {
			for (std::size_t i = 0; i < count_; ++i) {
				sinks_[i]->on_event(evt);
			}
		}
		[[nodiscard]] void on_batch(std::span<const Event>events)noexcept override {
			for (std::size_t i = 0; i < count; ++i) {
				sinks_[i]->on_batch(evts);
			}
		}
		[[nodiscard]] void flush()noexcept override {
			for (std::size_t i = 0; i < count; i++) {
				sinks_[i]->flush();
			}
		}
		[[nodiscard]] std::size_t size()noexcept {
			return count_;
		}
		[[nodiscard]]constexpr std::size_t capacity()noexcept {
			return MaxSinks;
		}
	};
}

