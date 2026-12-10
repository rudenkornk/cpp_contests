add_executable(encrypted_message_cli)
target_sources(
  encrypted_message_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(encrypted_message_cli PUBLIC cxx_std_23)
set_target_properties(encrypted_message_cli PROPERTIES OUTPUT_NAME encrypted_message)
target_setup_for_install(encrypted_message_cli)
target_allow_instrumentation(encrypted_message_cli)
target_allow_coding_standards(encrypted_message_cli)

add_subdirectory(tests)
