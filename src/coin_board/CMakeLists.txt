add_executable(coin_board_cli)
target_sources(
  coin_board_cli
  PUBLIC FILE_SET
          CXX_MODULES
          FILES
            solution.cppm
)
target_compile_features(coin_board_cli PUBLIC cxx_std_23)
set_target_properties(coin_board_cli PROPERTIES OUTPUT_NAME coin_board)
target_setup_for_install(coin_board_cli)
target_allow_instrumentation(coin_board_cli)
target_allow_coding_standards(coin_board_cli)

add_subdirectory(tests)
