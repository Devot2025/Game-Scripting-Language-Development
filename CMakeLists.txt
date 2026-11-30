cmake_minimum_required(VERSION 3.13)
project(speed_charm_event C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)
enable_testing()
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -fsanitize=address -fno-omit-frame-pointer")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -fsanitize=address -fno-omit-frame-pointer")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address,undefined")
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(SCE_DYNAMIC_LINK_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/link")

file(MAKE_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}")
add_library("sce_run_vm" STATIC
	"sce_run_vm.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)

add_library("sce_ctx_heap" STATIC
	"sce_ctx_heap.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)

add_executable(
	"speed_charm_event"
	"app_1.c"
	"sce_speed_alloc.c"
	"sce_speed_alloc_leak.c"
	"sce_bytes.c"
	"sce_ir.c"
	"sce_run.c"
	"sce_error_object.c"
	"sce_dynamic_link.c"
	"sce_cmp_operator.c"
	"sce_array_list.c"
	"sce_stack_object.c"
	"sce_vector.c"
	"ggmath/sgg_vec.c"
	"sce_ctx_setter_symbols.c"
)

add_library("sce_math" SHARED 
	"sce_math.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)

add_library("sce_lexer" SHARED
	"sce_lexer.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)

add_library("sce_parser" SHARED
	"sce_parser.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)
add_library("sce_system_call_imp" SHARED
	"sce_system_call_imp.c"
	"sce_array_list.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)
set_target_properties(
    sce_run_vm
    sce_ctx_heap
    sce_math
    sce_lexer
    sce_parser
    sce_system_call_imp
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
    LIBRARY_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
    RUNTIME_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
)
target_include_directories(sce_math
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_lexer
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_parser
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_ctx_heap
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_run_vm
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_system_call_imp
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(speed_charm_event
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)
target_link_libraries(sce_math PRIVATE m)
target_link_libraries(sce_parser PRIVATE sce_lexer)
target_link_libraries(sce_system_call_imp PRIVATE sce_ctx_heap)
target_link_libraries(speed_charm_event PRIVATE sce_system_call_imp sce_lexer sce_parser sce_ctx_heap sce_run_vm PRIVATE m)

add_test(
	NAME scripting_pipeline
	COMMAND speed_charm_event "${CMAKE_CURRENT_SOURCE_DIR}/pipeline_test.sce" PIPELINE_TEST
)
set_tests_properties(scripting_pipeline PROPERTIES PASS_REGULAR_EXPRESSION "PIPELINE_PASS")
