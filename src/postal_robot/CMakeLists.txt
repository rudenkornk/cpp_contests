add_executable(postal_robot_cli)
target_sources(
  postal_robot_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(postal_robot_cli PUBLIC cxx_std_23)
set_target_properties(postal_robot_cli PROPERTIES OUTPUT_NAME postal_robot)
target_setup_for_install(postal_robot_cli)
target_allow_instrumentation(postal_robot_cli)
target_allow_coding_standards(postal_robot_cli)

add_subdirectory(tests)
