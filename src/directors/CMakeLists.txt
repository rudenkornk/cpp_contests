add_executable(directors_cli)
target_sources(
  directors_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(directors_cli PUBLIC cxx_std_23)
set_target_properties(directors_cli PROPERTIES OUTPUT_NAME directors)
target_setup_for_install(directors_cli)
target_allow_instrumentation(directors_cli)
target_allow_coding_standards(directors_cli)

add_subdirectory(tests)
