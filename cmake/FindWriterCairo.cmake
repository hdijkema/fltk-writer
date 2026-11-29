# Explicit static SDK contract qualified by Typelior's output proof (ADR-026).
find_package(freetype 2.15 CONFIG REQUIRED)
find_path(WriterCairo_INCLUDE_DIR cairo.h HINTS "${CAIRO_ROOT}/include/cairo")
foreach(name cairo pixman-1 z)
    string(MAKE_C_IDENTIFIER "${name}" variable)
    find_file(WriterCairo_${variable}_LIBRARY NAMES "lib${name}.a" "${name}.lib"
        HINTS "${CAIRO_ROOT}/lib")
endforeach()
include(FindPackageHandleStandardArgs)
find_package_handle_standard_args(WriterCairo REQUIRED_VARS WriterCairo_INCLUDE_DIR
    WriterCairo_cairo_LIBRARY WriterCairo_pixman_1_LIBRARY WriterCairo_z_LIBRARY)
if(WriterCairo_FOUND AND NOT TARGET WriterCairo::WriterCairo)
    add_library(WriterCairo::WriterCairo STATIC IMPORTED)
    set_target_properties(WriterCairo::WriterCairo PROPERTIES
        IMPORTED_LOCATION "${WriterCairo_cairo_LIBRARY}"
        INTERFACE_INCLUDE_DIRECTORIES "${WriterCairo_INCLUDE_DIR}"
        INTERFACE_LINK_LIBRARIES "Freetype::Freetype;${WriterCairo_pixman_1_LIBRARY};${WriterCairo_z_LIBRARY}")
    if(WIN32)
        set_property(TARGET WriterCairo::WriterCairo APPEND PROPERTY
            INTERFACE_COMPILE_DEFINITIONS CAIRO_WIN32_STATIC_BUILD)
        set_property(TARGET WriterCairo::WriterCairo APPEND PROPERTY
            INTERFACE_LINK_LIBRARIES gdi32 msimg32 ole32)
    endif()
endif()
