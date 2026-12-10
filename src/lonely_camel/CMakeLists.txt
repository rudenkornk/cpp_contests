add_executable(lonely_camel_cli)
target_sources(
  lonely_camel_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(lonely_camel_cli PUBLIC cxx_std_23)
set_target_properties(lonely_camel_cli PROPERTIES OUTPUT_NAME lonely_camel)
target_setup_for_install(lonely_camel_cli)
target_allow_instrumentation(lonely_camel_cli)
target_allow_coding_standards(lonely_camel_cli)

add_subdirectory(tests)
