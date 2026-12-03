cmake_minimum_required(VERSION 3.10)

project(app LANGUAGES CXX)

# set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# for dll import use case 
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Shader目录
set(SHADER_SOURCE_DIR ${CMAKE_SOURCE_DIR}/shaders)
# SPIR-V输出目录
set(SHADER_BINARY_DIR ${CMAKE_SOURCE_DIR}/assets/shaders)
# glslangValidator
set(GLSLANG_VALIDATOR
    ${CMAKE_SOURCE_DIR}/tools/glsl/glslang.exe)
# 搜索所有Shader
file(GLOB_RECURSE GLSL_FILES
    CONFIGURE_DEPENDS
    "${SHADER_SOURCE_DIR}/*.vert"
    "${SHADER_SOURCE_DIR}/*.frag"
    "${SHADER_SOURCE_DIR}/*.comp"
)

set(SPV_FILES)
foreach(GLSL ${GLSL_FILES})
    get_filename_component(FILE_NAME ${GLSL} NAME)

    set(SPV ${SHADER_BINARY_DIR}/${FILE_NAME}.spv)
    add_custom_command(
        OUTPUT ${SPV}
        COMMAND
            ${GLSLANG_VALIDATOR}
            -V
            ${GLSL}
            -o
            ${SPV}
        DEPENDS
            ${GLSL}
        COMMENT "Compiling Shader ${FILE_NAME}"
        VERBATIM
    )

    list(APPEND SPV_FILES ${SPV})
endforeach()

add_custom_target(
    Shaders
    ALL
    DEPENDS
    ${SPV_FILES}
)

file(GLOB_RECURSE ZIDIAN_SRCS CONFIGURE_DEPENDS 
    "src/*.cpp" 
    "src/*.h" 
    "include/*.h"
)

file(GLOB_RECURSE APP_SRCS CONFIGURE_DEPENDS 
    "sandbox/*.cpp" 
    "sandbox/*.h"
)

add_library(glfw3 STATIC IMPORTED)

if (MSVC)
    message(STATUS "Using Windows MSVC compiler")
    set_target_properties(glfw3 PROPERTIES
        IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/lib/windows_msvc/glfw3.lib
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/vendor/glfw/include
    )
else()
    message(STATUS "Using Windows msys urt64 compiler")
    set_target_properties(glfw3 PROPERTIES
        IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/lib/windows/libglfw3.a
        INTERFACE_INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/vendor/glfw/include
    )
endif()

set(FREETYPE_ROOT
    "${CMAKE_SOURCE_DIR}/vendor/freetype"
)

find_path(FREETYPE_INCLUDE_DIRS
    ft2build.h
    PATHS "${FREETYPE_ROOT}/include/freetype2"
    NO_DEFAULT_PATH
)

if (MSVC)
    find_library(FREETYPE_LIBRARY
        NAMES freetype
        PATHS "${CMAKE_SOURCE_DIR}/lib/windows_msvc"
        NO_DEFAULT_PATH
    )
else()
    find_library(FREETYPE_LIBRARY
        NAMES freetype
        PATHS "${CMAKE_SOURCE_DIR}/lib/windows"
        NO_DEFAULT_PATH
    )
endif()

if(NOT FREETYPE_INCLUDE_DIRS OR NOT FREETYPE_LIBRARY)
    message(FATAL_ERROR "FreeType not found!")
endif()

# set_target_properties(glfw3 PROPERTIES
#     IMPORTED_LOCATION ${CMAKE_CURRENT_SOURCE_DIR}/lib/windows/libglfw3.a
# )

target_include_directories(glfw3 INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glfw/include
)

add_library(vulkan SHARED IMPORTED)
set_target_properties(vulkan PROPERTIES
    IMPORTED_IMPLIB
        ${CMAKE_CURRENT_SOURCE_DIR}/lib/windows/vulkan-1.lib
)
target_include_directories(vulkan INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/vendor/vk
)

# add_compile_options(-Wno-deprecated-declarations)

function(ignore_warning_msvc TARGET)
    target_compile_options(${TARGET} PRIVATE
        /wd5045
        /wd4267
        /wd4464
        /wd4819
        /wd4996
        /wd4244
        /wd4099
        /wd4834
        /wd4514
        /wd4820
        /wd4100
        /wd4365
        /wd4625
        /wd4626
        /wd5026
        /wd5027
        /wd4774
        /wd5204
        /wd4355
        /wd4018
    )
endfunction()

add_executable(${PROJECT_NAME} 
    ${APP_SRCS} 
    ${ZIDIAN_SRCS}
)

if (MSVC)
    # set_target_properties(${PROJECT_NAME} PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
    ignore_warning_msvc()
else()
    set_target_properties(${PROJECT_NAME} PROPERTIES
        COMPILE_FLAGS "-Wno-deprecated-declarations"
    )
endif()

target_link_libraries(${PROJECT_NAME} 
    PRIVATE 
        glfw3
        vulkan
        ${FREETYPE_LIBRARY}
)

target_include_directories(${PROJECT_NAME}
    PRIVATE 
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${FREETYPE_INCLUDE_DIRS}
)

add_dependencies(${PROJECT_NAME} Shaders)


# =========================
# Optional Export Headers
# cmake -S . -B build_msvc -DEXPORT_ZIDIAN_HEADERS=ON
# cmake --build build_msvc --config Release
# =========================

option(EXPORT_ZIDIAN_HEADERS
    "Export ZidianRenderer public headers"
    OFF
)

if(EXPORT_ZIDIAN_HEADERS)

    file(GLOB_RECURSE ZIDIAN_HEADERS CONFIGURE_DEPENDS
        "${CMAKE_SOURCE_DIR}/src/*.h"
    )

    set(EXPORT_INCLUDE_DIR "${CMAKE_BINARY_DIR}/include")

    add_custom_target(ExportHeaders ALL)

    foreach(HEADER ${ZIDIAN_HEADERS})

        file(RELATIVE_PATH REL_PATH
            "${CMAKE_SOURCE_DIR}/src"
            "${HEADER}"
        )

        get_filename_component(REL_DIR
            "${REL_PATH}"
            DIRECTORY
        )

        add_custom_command(TARGET ExportHeaders POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
                "${EXPORT_INCLUDE_DIR}/${REL_DIR}"

            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${HEADER}"
                "${EXPORT_INCLUDE_DIR}/${REL_PATH}"
        )

    endforeach()

endif()

# =========================
# Optional ZidianRenderer DLL
# cmake -S . -B build_msvc -DBUILD_ZIDIAN_DLL=ON
# cmake --build build_msvc --config Release
# =========================
option(BUILD_ZIDIAN_DLL
    "Build ZidianRenderer shared library"
    OFF
)

if(BUILD_ZIDIAN_DLL)
    set(ZidianRenderer zidian)
    add_library(${ZidianRenderer} SHARED
        ${ZIDIAN_SRCS}
    )

    target_include_directories(${ZidianRenderer}
        PUBLIC
            ${CMAKE_CURRENT_SOURCE_DIR}/include
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src
            ${FREETYPE_INCLUDE_DIRS}
    )

    target_link_libraries(${ZidianRenderer}
        PRIVATE
            glfw3
            vulkan
            ${FREETYPE_LIBRARY}
    )

    add_dependencies(${ZidianRenderer} Shaders)

    if(MSVC)
        ignore_warning_msvc(${ZidianRenderer})

        set_target_properties(${ZidianRenderer} PROPERTIES
            WINDOWS_EXPORT_ALL_SYMBOLS ON
        )
    else()
        target_compile_options(${ZidianRenderer} PRIVATE
            -Wno-deprecated-declarations
        )
    endif()
endif()
