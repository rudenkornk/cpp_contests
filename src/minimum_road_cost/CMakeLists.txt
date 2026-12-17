add_executable(minimum_road_cost_cli)
target_sources(
  minimum_road_cost_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(minimum_road_cost_cli PUBLIC cxx_std_23)
set_target_properties(minimum_road_cost_cli PROPERTIES OUTPUT_NAME minimum_road_cost)
target_setup_for_install(minimum_road_cost_cli)
target_allow_instrumentation(minimum_road_cost_cli)
target_allow_coding_standards(minimum_road_cost_cli)

add_subdirectory(tests)
