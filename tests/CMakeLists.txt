find_package(GTest CONFIG REQUIRED)
find_package(Catch2 CONFIG REQUIRED)

add_executable(aurora_engine_tests
    fix_codec_test.cpp
    instrument_cache_test.cpp
    journal_test.cpp
    metric_registry_test.cpp
    order_book_test.cpp
    order_test.cpp
    order_validator_test.cpp
    position_keeper_test.cpp
    risk_engine_test.cpp
    smart_router_test.cpp
)

target_link_libraries(aurora_engine_tests PRIVATE
    aurora_engine
    GTest::gtest_main
    Catch2::Catch2WithMain
)
