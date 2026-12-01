cmake_minimum_required(VERSION 3.16)
project(lab10 LANGUAGES CXX)

add_executable(lab10 main.cpp graph.cpp graph.h)
target_compile_features(lab10 PRIVATE cxx_std_11)
if(MSVC)
    target_compile_options(lab10 PRIVATE /utf-8)
elseif(MINGW)
    get_filename_component(mingw_bin "${CMAKE_CXX_COMPILER}" DIRECTORY)
    file(GLOB runtime_dlls "${mingw_bin}/libgcc_s_*-1.dll"
         "${mingw_bin}/libstdc++-6.dll" "${mingw_bin}/libwinpthread-1.dll")
    if(runtime_dlls)
        add_custom_command(TARGET lab10 POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${runtime_dlls} "$<TARGET_FILE_DIR:lab10>"
            VERBATIM)
    endif()
endif()
