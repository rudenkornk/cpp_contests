add_executable(maximum_company_size_cli)
target_sources(
  maximum_company_size_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(maximum_company_size_cli PUBLIC cxx_std_23)
set_target_properties(maximum_company_size_cli PROPERTIES OUTPUT_NAME maximum_company_size)
target_setup_for_install(maximum_company_size_cli)
target_allow_instrumentation(maximum_company_size_cli)
target_allow_coding_standards(maximum_company_size_cli)

add_subdirectory(tests)
