add_executable(spanning_tree_cli)
target_sources(
  spanning_tree_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(spanning_tree_cli PUBLIC cxx_std_23)
set_target_properties(spanning_tree_cli PROPERTIES OUTPUT_NAME spanning_tree)
target_setup_for_install(spanning_tree_cli)
target_allow_instrumentation(spanning_tree_cli)
target_allow_coding_standards(spanning_tree_cli)

add_subdirectory(tests)
