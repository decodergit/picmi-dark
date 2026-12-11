include_directories(
    ${CMAKE_SOURCE_DIR}/src/gui
    ${CMAKE_SOURCE_DIR}/src/logic
    ${CMAKE_SOURCE_DIR}
)

add_executable(cellclick_test cellclick_test.cpp cellclick_test.h)
add_dependencies(cellclick_test theme-picmi.svgz)
add_test(NAME cellclick_test COMMAND cellclick_test)
ecm_mark_as_test(cellclick_test)
set_tests_properties(cellclick_test PROPERTIES
    # Renderer looks for themes/picmi.svgz relative to the working directory,
    # which is the directory the theme is generated into.
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    # No display is needed: the test sends mouse events through the viewport.
    ENVIRONMENT "QT_QPA_PLATFORM=offscreen;XDG_CONFIG_HOME=${CMAKE_BINARY_DIR}/test-home/config;XDG_DATA_HOME=${CMAKE_BINARY_DIR}/test-home/data;XDG_CACHE_HOME=${CMAKE_BINARY_DIR}/test-home/cache"
)

target_link_libraries(cellclick_test
    picmi_gui
    picmi_logic
    Qt6::Test
    Qt6::Widgets
    KF6::IconThemes
    KF6::XmlGui
    KDEGames6
)

# vim:set ts=4 sw=4 et:
