cmake_minimum_required(VERSION 3.25...4.2)

cmake_policy(SET CMP0091 NEW)

project(rec2 C)

include(CMakeDependentOption)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}" CACHE PATH "Runtime directory")

message(STATUS "Compiler: ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}")
# Carmageddon 2 was built with Visual Studio 5 (MSVC 11.0)
if(WIN32 AND CMAKE_C_COMPILER_ID STREQUAL "MSVC" AND CMAKE_C_COMPILER_VERSION VERSION_EQUAL "11.0")
    option(REC2_MATCHING "Matching build" TRUE)
else()
    set(REC2_MATCHING FALSE CACHE BOOL "Matching build")
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
if(REC2_MATCHING)
    message(STATUS "Matching build")
    add_compile_definitions(-DREC2_MATCHING)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "")
    # Embed debug information (/Z7) for Debug and RelWithDebInfo configuration type
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")
#    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")

    set(CMAKE_C_FLAGS "/W3 /GX /DWIN32 /D_WINDOWS")
    set(CMAKE_C_FLAGS_DEBUG "/Gm /Od /D_DEBUG /MLd")
    set(CMAKE_C_FLAGS_RELEASE "/O2 /Ob2 /G5 /DNDEBUG /ML")
    set(CMAKE_C_FLAGS_RELWITHDEBINFO "/O2 /Ob2 /G5 /DNDEBUG /ML")
    set(CMAKE_C_FLAGS_MINSIZEREL "/Os /DNDEBUG /ML")

    set(CMAKE_CXX_FLAGS "${CMAKE_C_FLAGS}")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG}")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE}")
    set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "${CMAKE_C_FLAGS_RELWITHDEBINFO}")
    set(CMAKE_CXX_FLAGS_MINSIZEREL "${CMAKE_C_FLAGS_MINSIZEREL}")

    set(CMAKE_EXE_LINKER_FLAGS "/machine:I386")
    set(CMAKE_EXE_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_EXE_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")# /OPT:REF")
    set(CMAKE_EXE_LINKER_FLAGS_MINSIZEREL "/incremental:no")

    set(CMAKE_STATIC_LINKER_FLAGS "/machine:I386")

    set(CMAKE_SHARED_LINKER_FLAGS "/machine:I386")
    set(CMAKE_SHARED_LINKER_FLAGS_DEBUG "/incremental:yes /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "/incremental:no")
    set(CMAKE_SHARED_LINKER_FLAGS_RELWITHDEBINFO "/incremental:no /debug")
    set(CMAKE_SHARED_LINKER_FLAGS_MINSIZEREL "/incremental:no")
endif()

if(REC2_MATCHING)
    include_directories("${PROJECT_SOURCE_DIR}/src/msvc500/include")
    add_compile_definitions(-DREC2_MATCHING)
    add_compile_options(-Gr) # __fastcall calling convention
endif()

set(REC2_EDITIONS _hw _sw _cheat)

set(REC2_PLATFORM_CHOICES)
if(WIN32)
    list(APPEND REC2_PLATFORM_CHOICES "WIN32")
endif()
if(NOT REC2_MATCHING)
    list(APPEND REC2_PLATFORM_CHOICES "SDL3")
endif()
if(WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(REC2_PLATFORM_DEFAULT "WIN32")
else()
    set(REC2_PLATFORM_DEFAULT "SDL3")
endif()
set(REC2_PLATFORM "${REC2_PLATFORM_DEFAULT}" CACHE STRING "rec2 platform")
set_property(CACHE REC2_PLATFORM PROPERTY STRINGS "${REC2_PLATFORM_CHOICES}")
if(NOT REC2_PLATFORM IN_LIST REC2_PLATFORM_CHOICES)
    message(FATAL_ERROR "Invalid REC2_PLATFORM=${REC2_PLATFORM} (choices=${REC2_PLATFORM_CHOICES})")
endif()
message(STATUS "REC2_PLATFORM=${REC2_PLATFORM} (choices=${REC2_PLATFORM_CHOICES})")
foreach(choice IN LISTS REC2_PLATFORM_CHOICES)
    if(REC2_PLATFORM STREQUAL "${choice}")
        set(REC2_PLATFORM_${choice} TRUE)
    else()
        set(REC2_PLATFORM_${choice} FALSE)
    endif()
endforeach()

option(KEEP_ACTIVE_IN_BACKGROUND "Keep the game active when alt-tabbing to another application" OFF)
cmake_dependent_option(REC2_VENDORED "Use vendored dependencies" ON "NOT REC2_MATCHING" ON)
option(REC2_WERROR "Treat warnings as errors" OFF)
cmake_dependent_option(REC2_FIX_BUGS "Fix rec2 bugs" ON "NOT REC2_MATCHING" OFF)

if(NOT MSVC)
    add_compile_options(-Wno-format-overflow)
endif()

if(REC2_VENDORED)
    add_subdirectory(external/libtiff EXCLUDE_FROM_ALL)
    add_subdirectory(external/zlib EXCLUDE_FROM_ALL)
else()
    find_package(TIFF REQUIRED)
    find_package(ZLIB REQUIRED)
endif()

add_subdirectory(external/dummyqt)
add_subdirectory(external/iforce2)
add_subdirectory(external/smackw32)

if(MSVC AND REC2_VENDORED)
    add_subdirectory(external/dxsdk EXCLUDE_FROM_ALL)
else()
    if(MSVC)
        set(dxsdk_path "${CMAKE_CURRENT_SOURCE_DIR}/external/dxsdk/dxsdk/lib")

        add_library(DirectX::dinput SHARED IMPORTED)
        find_library(DINPUT_LIBRARY NAMES dinput PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dinput PROPERTY IMPORTED_IMPLIB "${DINPUT_LIBRARY}")

        add_library(DirectX::dxguid SHARED IMPORTED)
        find_library(DXGUID_LIBRARY NAMES dxguid PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::dxguid PROPERTY IMPORTED_IMPLIB "${DXGUID_LIBRARY}")

        add_library(DirectX::d3dim SHARED IMPORTED)
        find_library(D3DIM_LIBRARY NAMES d3dim PATHS "${dxsdk_path}")
        set_property(TARGET DirectX::d3dim PROPERTY IMPORTED_IMPLIB "${D3DIM_LIBRARY}")
    else()
        add_library(DirectX_dinput INTERFACE)
        target_link_libraries(DirectX_dinput INTERFACE "dinput")
        add_library(DirectX::dinput ALIAS DirectX_dinput)

        add_library(DirectX_dxguid INTERFACE)
        target_link_libraries(DirectX_dxguid INTERFACE "dxguid")
        add_library(DirectX::dxguid ALIAS DirectX_dxguid)

        add_library(DirectX_d3dim INTERFACE)
        target_link_libraries(DirectX_d3dim INTERFACE "d3dim")
        add_library(DirectX::d3dim ALIAS DirectX_d3dim)
    endif()
endif()

if(REC2_WERROR)
    if(MSVC)
        add_compile_options(/WX)
    else()
        add_compile_options(-Werror)
    endif()
endif()

if(KEEP_ACTIVE_IN_BACKGROUND)
    add_compile_definitions(KEEP_ACTIVE_IN_BACKGROUND)
endif()

if(NOT REC2_MATCHING)
    if(MSVC)
        add_compile_options(/GL- /W3)
        add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
    else()
        add_compile_options(-Wall -Wno-format-overflow)
    endif()
endif()

function(register_hw_sw_target TARGET)
    target_compile_definitions(${TARGET}_hw PUBLIC REC2_HW REC2_V102A)
    target_compile_definitions(${TARGET}_sw PUBLIC REC2_SW REC2_V102A)
    target_compile_definitions(${TARGET}_cheat PUBLIC REC2_HW REC2_CHEAT REC2_V101A)
    set_property(TARGET ${TARGET}_hw ${TARGET}_sw APPEND PROPERTY COMPATIBLE_INTERFACE_STRING REC2_EDITION)
    set_property(TARGET ${TARGET}_hw PROPERTY INTERFACE_REC2_EDITION HW)
    set_property(TARGET ${TARGET}_sw PROPERTY INTERFACE_REC2_EDITION SW)
    set_property(TARGET ${TARGET}_cheat PROPERTY INTERFACE_REC2_EDITION CHEAT)
endfunction()

add_subdirectory(src/brender)
add_subdirectory(src/carma2)
if(WIN32)
    add_subdirectory(src/launcher)
endif()

set(CARM2_LOCATION "" CACHE FILEPATH "Path of Carmageddon II")
if(CARM2_LOCATION)
    foreach(edition ${REC2_EDITIONS})
        add_custom_target(copy_rec2${edition}
            COMMEND "Copying rec2${edition} to \"${CARM2_LOCATION}\""
            COMMAND "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE_NAME:rec2${edition}>" "${CARM2_LOCATION}/$<TARGET_FILE_NAME:rec2${edition}>"
        )
    endforeach()
endif()

if(REC2_MATCHING)
    include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/reccmp.cmake")

    reccmp_add_target(rec2_hw ID CARMA2_HW)
    reccmp_add_target(rec2_sw ID CARMA2_SW)
    reccmp_add_target(rec2_cheat ID CARMA2_CHEAT)
    reccmp_add_target(brender_driver_d3d ID D3D)
    reccmp_add_target(carma2 ID LAUNCHER)

    reccmp_configure()

    set(FUNCTION_TOTAL_CARMA2_HW 5162)

    set(base_url "https://gist.githubusercontent.com/madebr/92b121cfd427c51b771fb614b4c893f4/raw/")
    add_custom_target(download-master-progress)
    add_custom_target(show-progress)

    get_property(RECCMP_TARGETS GLOBAL PROPERTY RECCMP_TARGETS)
    foreach(target ${RECCMP_TARGETS})
        get_property(reccmp_id TARGET "${target}" PROPERTY INTERFACE_RECCMP_ID)

        set(progress_local "${PROJECT_BINARY_DIR}/${reccmp_id}-progress-master.json")
        set(download_command COMMAND "${CMAKE_COMMAND}"
                "-DURL=${base_url}"
                "-DFILENAME_ONLINE=${reccmp_id}.json"
                "-DFILENAME_LOCAL=${progress_local}"
                "-P" "${PROJECT_SOURCE_DIR}/cmake/download-file.cmake"
        )
        add_custom_target(download-master-progress-${reccmp_id} ${download_command})
        add_dependencies(download-master-progress download-master-progress-${reccmp_id})
        add_custom_command(OUTPUT "${progress_local}" COMMAND ${download_command})

        set(reccmp_cmd reccmp-reccmp --target ${reccmp_id} --diff "${progress_local}")
        if(FUNCTION_TOTAL_${reccmp_id})
            list(APPEND reccmp_cmd --total ${FUNCTION_TOTAL_${reccmp_id}})
        endif()
        add_custom_target(show-progress-${reccmp_id}
                COMMENT "Compare progress of ${reccmp_id} with current git master"
                COMMAND ${reccmp_cmd}
                DEPENDS "${progress_local}"
        )
        add_dependencies(show-progress show-progress-${reccmp_id})
    endforeach()
endif()
