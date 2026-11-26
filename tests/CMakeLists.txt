add_executable(EngineTests test_main.cpp)
target_link_libraries(EngineTests PRIVATE EngineCore)
add_test(NAME EngineTests COMMAND EngineTests)
