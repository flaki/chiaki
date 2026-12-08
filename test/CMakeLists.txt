
add_library(munit "${CMAKE_CURRENT_SOURCE_DIR}/munit/munit.c")
target_include_directories(munit PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/munit")
# munit uses ATOMIC_VAR_INIT, which was removed in C23 (the default since GCC 15).
set_target_properties(munit PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED ON)

add_executable(chiaki-unit
		main.c
		http.c
		rpcrypt.c
		gkcrypt.c
		takion.c
		seqnum.c
		keystate.c
		reorderqueue.c
		fec.c
		test_log.c
		test_log.h
		regist.c
		discovery.c)

target_link_libraries(chiaki-unit chiaki-lib munit)

add_test(unit chiaki-unit)
