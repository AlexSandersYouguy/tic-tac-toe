# Embed the existing font so launching from any working directory is safe.
set(font_file "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts/Poppins-Medium.ttf")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${font_file}")
file(READ "${font_file}" font_bytes HEX)
# Keep generated source lines short enough for all supported compilers.
string(REPEAT "[0-9a-f]" 32 font_chunk_pattern)
string(REGEX REPLACE "(${font_chunk_pattern})" "\\1\n" font_bytes "${font_bytes}")
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," font_bytes "${font_bytes}")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(CONFIGURE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/generated/font_data.hpp" CONTENT
    "#pragma once\nnamespace ttt::resources {\ninline constexpr unsigned char font_data[] = {@font_bytes@};\n}\n" @ONLY)
