cmake_minimum_required(VERSION 3.13)
project(speed_charm_event C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)
enable_testing()
if(CMAKE_C_COMPILER_ID STREQUAL "GNU" AND NOT WIN32
	#NOT MSVC AND NOT WIN32
	)
	
#if(CMAKE_CXX_COMPILER_LOADED)
#set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")
#set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -fsanitize=address -fno-omit-frame-pointer")
#else()
add_compile_options(
	$<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C>>:-g>
	$<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C>>:-fsanitize=address,undefined>
	$<$<AND:$<CONFIG:Debug>,$<COMPILE_LANGUAGE:C>>:-fno-omit-frame-pointer>
)
add_link_options(
	$<$<CONFIG:Debug>:-fsanitize=address,undefined>
)
#endif()

#set(CMAKE_C_FLAGS 
#"${CMAKE_C_FLAGS}
# -g
# -fsanitize=address,undefined
# -fno-omit-frame-pointer"
#)
#set(CMAKE_EXE_LINKER_FLAGS
#"${CMAKE_EXE_LINKER_FLAGS}
#-fsanitize=address,undefined"
#)




endif()

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(SCE_DYNAMIC_LINK_FOLDER "${CMAKE_CURRENT_SOURCE_DIR}/link")
if(MSVC)
   
endif()

file(MAKE_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}")

add_library("sce_std_ext" STATIC
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_alloc.c"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext/ext_strs.c"
)

##add_library("sce_run_vm" STATIC
##	"sce_run_vm.c"
#)

add_library("sce_run_vm" STATIC
	"sce_run_vm.c"
	"sce_dynamic_link.c"
	"sce_runtuime_gc.c"
	"sce_search_symbols.c"
	"sce_run_vm_helper.c"
)

add_library("sce_runtime_vm" STATIC
	"sce_run.c"
	"sce_direct_memory.c"
	"sce_module_call.c"
	"sce_cmp_operator.c"
	"sce_ctx_exception.c"
	"sce_ctx_setter_symbols.c"
	"sce_mov_process.c"
)

add_library("sce_ctx_heap" STATIC
	"sce_ctx_heap.c"
)

add_library("sce_ctx_heap_import" STATIC
	"sce_ctx_heap.c"
)

if(MSVC)
    set(SCE_DYNAMIC_LINK_DEBUG_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}/Debug")
    set(SCE_DYNAMIC_LINK_RELEASE_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}/Release")
    add_compile_options(
        /W4
        /wd4100
	/std:c17
    )
    add_compile_definitions(_USE_MATH_DEFINES)
elseif(NOT WIN32)
    set(SCE_DYNAMIC_LINK_DEBUG_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}")
    set(SCE_DYNAMIC_LINK_RELEASE_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}")

    add_compile_options(
        -Wall
        -Wextra
        -Wunused-function
    )

    #set(CMAKE_C_FLAGS_DEBUG
    #    "${CMAKE_C_FLAGS_DEBUG} -g -fsanitize=address -fno-omit-frame-pointer"
    #)

    #add_link_options(
    #    -fsanitize=address,undefined
    #)
else()
   set(SCE_DYNAMIC_LINK_DEBUG_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}/Debug")
   set(SCE_DYNAMIC_LINK_RELEASE_FOLDER "${SCE_DYNAMIC_LINK_FOLDER}/Release")
   
    add_compile_options(
        -Wall
        -Wextra
        -Wunused-function
    )

endif()

add_executable(
	"speed_charm_event"
	"app_1.c"
	"sce_core.c"
	"sce_speed_alloc_leak.c"
	"sce_ir.c"
	"sce_vector.c"
	"ggmath/sgg_vec.c"
)

add_library("sce_bytes" SHARED
	"sce_bytes.c"
)

enable_language(ASM_NASM)










add_library("sce_kernel" SHARED 
	"sce_speed_alloc.c"
	"sce_stack_alloc.c"
	"sce_os_thread_basic.c"
	"sce_kenrel/memory.asm"
	# "sce_kernel.def"
)

if(WIN32)
target_compile_options(sce_kernel PRIVATE
	"$<$<COMPILE_LANGUAGE:ASM_NASM>:-DWINDOWS>"
)
elseif(UNIX)
target_compile_options(sce_kernel PRIVATE
	"$<$<COMPILE_LANGUAGE:ASM_NASM>:-DLINUX>"
)
else()
endif()
add_library("sce_math" SHARED 
	"sce_math.c"
)

add_library("sce_lexer"  STATIC
	"sce_lexer.c"
)

add_library("sce_parser"  STATIC
	"sce_parser.c"
)

add_library("sce_build_in_object" SHARED
	"sce_array_list.c"
	"sce_stack_object.c"
	"sce_status_object.c"
	"sce_system_file.c"
)
add_library("sce_system_call_imp" SHARED
	"sce_system_call_imp.c"
	"sce_system_call.c"
	#"sce_array_list.c"
)
set_target_properties(
    sce_runtime_vm
    sce_ctx_heap
    sce_ctx_heap_import
    sce_math
    sce_lexer
    sce_parser
    sce_kernel
    sce_bytes
    sce_run_vm
	sce_std_ext
    sce_system_call_imp
	sce_build_in_object
    PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
    RUNTIME_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
    LIBRARY_OUTPUT_DIRECTORY "${SCE_DYNAMIC_LINK_FOLDER}"
    #PROPERTIES
    #ARCHIVE_OUTPUT_DIRECTORY_DEBUG "${SCE_DYNAMIC_LINK_DEBUG_FOLDER}"
    #LIBRARY_OUTPUT_DIRECTORY_DEBUG "${SCE_DYNAMIC_LINK_DEBUG_FOLDER}"
    #RUNTIME_OUTPUT_DIRECTORY_DEBUG "${SCE_DYNAMIC_LINK_DEBUG_FOLDER}"
    #ARCHIVE_OUTPUT_DIRECTORY_RELEASE "${SCE_DYNAMIC_LINK_RELEASE_FOLDER}"
    #LIBRARY_OUTPUT_DIRECTORY_RELEASE "${SCE_DYNAMIC_LINK_RELEASE_FOLDER}"
    #RUNTIME_OUTPUT_DIRECTORY_RELEASE "${SCE_DYNAMIC_LINK_RELEASE_FOLDER}"

)

target_include_directories(sce_std_ext
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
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

target_include_directories(sce_ctx_heap_import
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_run_vm
PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)
target_include_directories(
sce_runtime_vm
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

target_include_directories(sce_system_call_imp
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)
target_include_directories(sce_build_in_object
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)
target_include_directories(sce_kernel PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
    "${CMAKE_CURRENT_SOURCE_DIR}/sce_kenrel"
)

target_include_directories(sce_bytes PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)

if(NOT MSVC AND NOT WIN32)
    target_link_libraries(sce_math PRIVATE m)
else()
   target_link_libraries(sce_math PRIVATE sce_kernel sce_build_in_object)
endif()
target_link_libraries(sce_kernel PRIVATE sce_std_ext)
#heap -> heap imp_heap
target_link_libraries(sce_bytes PRIVATE sce_kernel sce_kernel sce_ctx_heap sce_build_in_object)
target_link_libraries(sce_ctx_heap_import PRIVATE sce_build_in_object)
target_link_libraries(sce_ctx_heap PRIVATE sce_kernel)
target_link_libraries(sce_runtime_vm PRIVATE sce_system_call_imp)
target_link_libraries(sce_parser PRIVATE sce_lexer sce_kernel sce_std_ext)
target_link_libraries(sce_build_in_object PRIVATE sce_kernel sce_ctx_heap sce_run_vm)
target_link_libraries(sce_system_call_imp PRIVATE sce_ctx_heap_import sce_kernel sce_bytes sce_build_in_object sce_run_vm sce_std_ext)

if(MSVC OR WIN32)
#target_link_libraries(speed_charm_event PRIVATE
#    sce_system_call_imp
#    sce_lexer
#    sce_parser
#    	sce_run_vm
#	)		
	target_link_directories(speed_charm_event PRIVATE
	/usr/lib
	)
    target_link_libraries(speed_charm_event PRIVATE
        sce_system_call_imp sce_lexer sce_parser sce_kernel sce_ctx_heap_import sce_run_vm sce_runtime_vm sce_bytes sce_build_in_object 
		
    )
else()
    target_link_libraries(speed_charm_event PRIVATE
        sce_system_call_imp sce_lexer sce_parser sce_kernel sce_ctx_heap_import sce_run_vm sce_runtime_vm m sce_bytes sce_build_in_object
    )
endif()
target_include_directories(speed_charm_event
	PUBLIC
	"${CMAKE_CURRENT_SOURCE_DIR}"
	"${CMAKE_CURRENT_SOURCE_DIR}/std_ext"
)


#add_test(
#	NAME scripting_pipeline
#	COMMAND speed_charm_event "${CMAKE_CURRENT_SOURCE_DIR}/pipeline_test.sce" PIPELINE_TEST
#)

target_compile_definitions(sce_kernel PRIVATE SCE_C_DL_EXPORT)
target_compile_definitions(sce_lexer PRIVATE SCE_C_DL_EXPORT)
target_compile_definitions(sce_parser PRIVATE SCE_C_DL_EXPORT)
target_compile_definitions(sce_ctx_heap PRIVATE SCE_C_SL_EXPORT)
target_compile_definitions(sce_run_vm PRIVATE SCE_C_SL_EXPORT)
target_compile_definitions(sce_build_in_object PRIVATE SCE_C_DL_EXPORT)
target_compile_definitions(sce_math PRIVATE SCE_C_DL_EXPORT)

#target_compile_definitions(sce_ctx_heap_import PRIVATE SCE_C_DL_EXPORT)
#target_compile_definitions(sce_bytes PRIVATE SCE_C_DL_EXPORT)

#set_tests_properties(scripting_pipeline PROPERTIES PASS_REGULAR_EXPRESSION "PIPELINE_PASS")
