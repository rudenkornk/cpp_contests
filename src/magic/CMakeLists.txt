add_executable(magic_cli)
target_sources(
  magic_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(magic_cli PUBLIC cxx_std_23)
set_target_properties(magic_cli PROPERTIES OUTPUT_NAME magic)
target_setup_for_install(magic_cli)
target_allow_instrumentation(magic_cli)
target_allow_coding_standards(magic_cli)

add_subdirectory(tests)
