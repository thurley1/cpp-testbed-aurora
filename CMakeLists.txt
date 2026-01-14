cmake_minimum_required(VERSION 3.20)
project(aurora_engine VERSION 2.4.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

add_library(aurora_engine
    src/core/config.cpp
    src/core/config_loader.cpp
    src/core/logger.cpp
    src/core/shutdown_signal.cpp
    src/core/string_util.cpp
    src/core/system_clock.cpp
    src/core/thread_pool.cpp
    src/core/uuid.cpp
    src/execution/algo_registry.cpp
    src/execution/binary_codec.cpp
    src/execution/fix_codec.cpp
    src/execution/fix_message.cpp
    src/execution/fix_session.cpp
    src/execution/latency_budget.cpp
    src/execution/legacy_venue_bridge.cpp
    src/execution/routing_table.cpp
    src/execution/slicer.cpp
    src/execution/smart_router.cpp
    src/execution/twap_algo.cpp
    src/execution/venue_adapter.cpp
    src/execution/vwap_algo.cpp
    src/marketdata/bar_builder.cpp
    src/marketdata/book_builder.cpp
    src/marketdata/conflator.cpp
    src/marketdata/feed_health_monitor.cpp
    src/marketdata/multicast_feed.cpp
    src/marketdata/order_book.cpp
    src/marketdata/price_math.cpp
    src/marketdata/replay_feed.cpp
    src/marketdata/shm_transport.cpp
    src/marketdata/subscription_manager.cpp
    src/marketdata/tick_aggregator.cpp
    src/orders/child_order.cpp
    src/orders/fill_ledger.cpp
    src/orders/in_memory_order_store.cpp
    src/orders/order.cpp
    src/orders/order_event_bus.cpp
    src/orders/order_keys.cpp
    src/orders/order_router.cpp
    src/orders/order_validator.cpp
    src/orders/parent_order.cpp
    src/refdata/file_instrument_repository.cpp
    src/refdata/fx_rate_table.cpp
    src/refdata/instrument.cpp
    src/refdata/instrument_cache.cpp
    src/refdata/trading_calendar.cpp
    src/refdata/venue_directory.cpp
    src/risk/concentration_check.cpp
    src/risk/exposure_calculator.cpp
    src/risk/fat_finger_check.cpp
    src/risk/kill_switch.cpp
    src/risk/limit_set.cpp
    src/risk/margin_model.cpp
    src/risk/notional_check.cpp
    src/risk/position_keeper.cpp
    src/risk/risk_engine.cpp
    src/store/compactor.cpp
    src/store/journal.cpp
    src/store/journal_reader.cpp
    src/store/journal_writer.cpp
    src/store/recovery_coordinator.cpp
    src/store/snapshot_store.cpp
    src/store/wal.cpp
    src/telemetry/health_registry.cpp
    src/telemetry/histogram.cpp
    src/telemetry/metric_registry.cpp
    src/telemetry/prometheus_sink.cpp
    src/telemetry/sampler.cpp
    src/telemetry/statsd_sink.cpp
    src/telemetry/tracer.cpp
)

target_include_directories(aurora_engine PUBLIC include)
target_link_libraries(aurora_engine PRIVATE fmt::fmt spdlog::spdlog nlohmann_json::nlohmann_json)

add_subdirectory(tests)
