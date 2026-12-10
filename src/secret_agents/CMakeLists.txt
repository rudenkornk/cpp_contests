add_executable(secret_agents_cli)
target_sources(
  secret_agents_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(secret_agents_cli PUBLIC cxx_std_23)
set_target_properties(secret_agents_cli PROPERTIES OUTPUT_NAME secret_agents)
target_setup_for_install(secret_agents_cli)
target_allow_instrumentation(secret_agents_cli)
target_allow_coding_standards(secret_agents_cli)

add_subdirectory(tests)
