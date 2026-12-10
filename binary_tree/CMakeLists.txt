add_library(binary_tree INTERFACE)
add_library(rb_tree INTERFACE)
target_include_directories(binary_tree INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(rb_tree INTERFACE binary_tree)