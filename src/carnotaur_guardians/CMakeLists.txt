add_executable(carnotaur_guardians_cli)
target_sources(
  carnotaur_guardians_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(carnotaur_guardians_cli PUBLIC cxx_std_23)
set_target_properties(carnotaur_guardians_cli PROPERTIES OUTPUT_NAME carnotaur_guardians)
target_setup_for_install(carnotaur_guardians_cli)
target_allow_instrumentation(carnotaur_guardians_cli)
target_allow_coding_standards(carnotaur_guardians_cli)

add_subdirectory(tests)
